#include <stdint.h>

#define SCB_CCR      (*(volatile uint32_t *)0xE000ED14U)
#define CCR_UNALIGN_TRP (1U << 3)
#define CCR_DIV_0_TRP   (1U << 4)

#define N_SAMPLES    8U

/* Phần 1: lỗi ghi lố mảng (off-by-one) */
struct ctx {
    uint16_t samples[N_SAMPLES];  /* 8 mẫu đo, chỉ số hợp lệ 0..7 */
    uint16_t limit;               /* ngưỡng báo động, nằm NGAY SAU mảng */
};

struct ctx g_ctx = { {0}, 1000U };  /* limit ban đầu = 1000 */
uint32_t g_alarms;                  /* số mẫu vượt ngưỡng */

/* Phần 2: chọn loại lỗi để tạo HardFault, đổi bằng GDB: set var g_test = 1 */
volatile uint32_t g_test = 0U;
volatile uint32_t g_result;

static void fill_samples(void)
{
    uint32_t i;
    for (i = 0U; i <= N_SAMPLES; i++) {        /* LỖI: phải là i < N_SAMPLES */
        g_ctx.samples[i] = (uint16_t)(i * 150U);
    }
}

static uint32_t count_alarms(void)
{
    uint32_t i;
    uint32_t n = 0U;
    for (i = 0U; i < N_SAMPLES; i++) {
        if (g_ctx.samples[i] > g_ctx.limit) {
            n++;
        }
    }
    return n;
}

static void helper(void)
{
    g_result = 42U;
}

static void run_fault_test(uint32_t test)
{
    switch (test) {
    case 1U:                                   /* lệnh không tồn tại */
        __asm volatile ("udf #0");
        break;
    case 2U: {                                 /* nhảy tới địa chỉ chẵn: mất bit Thumb */
        uint32_t addr = (uint32_t)&helper & ~1U;
        void (*fp)(void) = (void (*)(void))addr;
        fp();
        break;
    }
    case 3U: {                                 /* đọc 4 byte ở địa chỉ lẻ khi đã bật bẫy */
        volatile uint8_t buf[8] = {1, 2, 3, 4, 5, 6, 7, 8};
        SCB_CCR |= CCR_UNALIGN_TRP;
        g_result = *(volatile uint32_t *)&buf[1];
        break;
    }
    case 4U: {                                 /* chia cho 0 khi đã bật bẫy */
        volatile uint32_t a = 10U;
        volatile uint32_t b = 0U;
        SCB_CCR |= CCR_DIV_0_TRP;
        g_result = a / b;
        break;
    }
    case 5U:                                   /* đọc vùng không có bộ nhớ (chỉ chip thật/Renode) */
        g_result = *(volatile uint32_t *)0x60000000U;
        break;
    default:
        break;
    }
}

int main(void)
{
    fill_samples();
    g_alarms = count_alarms();                 /* mong đợi 1 (mẫu 1050 > 1000) */

    run_fault_test(g_test);

    for (;;) {
    }
}
