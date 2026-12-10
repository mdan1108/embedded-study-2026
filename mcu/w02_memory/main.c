#include <stdint.h>

#define RCC_APB2ENR  (*(volatile uint32_t *)0x40021018U)
#define GPIOC_CRH    (*(volatile uint32_t *)0x40011004U)
#define GPIOC_ODR    (*(volatile uint32_t *)0x4001100CU)

#define BLINK_DELAY  400000U

const uint32_t lookup[4] = {10U, 20U, 30U, 40U};  /* hằng số: Flash (.rodata) */
uint32_t g_init = 0x11111111U;                    /* global có giá trị đầu: .data */
uint32_t g_zero;                                  /* global chưa gán: .bss */
static uint32_t s_total = 5U;                     /* static toàn file có giá trị đầu: .data */
__attribute__((section(".noinit")))
uint32_t boot_marker;                             /* startup không đụng tới: .noinit */

static uint32_t add_square(uint32_t a, uint32_t b)
{
    uint32_t sum = a + b;                         /* biến local: nằm trên stack */
    return sum * sum;
}

static uint32_t compute(uint32_t x)
{
    static uint32_t s_calls;                      /* static trong hàm: .bss, giữ giá trị */
    uint32_t local = x + 1U;                      /* biến local */
    s_calls++;
    return add_square(local, lookup[x & 3U]);
}

static void delay(volatile uint32_t count)
{
    while (count > 0U) {
        count--;
    }
}

int main(void)
{
    uint32_t result;

    boot_marker++;                                /* đếm số lần chạy qua main */
    RCC_APB2ENR |= (1U << 4);                     /* bật clock GPIOC */
    GPIOC_CRH &= ~(0xFU << 20);
    GPIOC_CRH |=  (0x2U << 20);                   /* PC13 là output */

    for (;;) {
        result = compute(g_zero);
        s_total += result;
        g_zero++;
        GPIOC_ODR ^= (1U << 13);                  /* đảo LED */
        delay(BLINK_DELAY);
    }
}
