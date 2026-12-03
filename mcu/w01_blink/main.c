#include <stdint.h>

#define RCC_APB2ENR  (*(volatile uint32_t *)0x40021018U)
#define GPIOC_CRH    (*(volatile uint32_t *)0x40011004U)
#define GPIOC_ODR    (*(volatile uint32_t *)0x4001100CU)

const char fw_version[] = "W01";   /* hằng số, nằm trong Flash */
uint32_t blink_delay = 400000U;    /* biến có giá trị đầu */
uint32_t blink_count;              /* biến chưa gán giá trị */

static void delay(volatile uint32_t count)
{
    while (count > 0U) {
        count--;
    }
}

int main(void)
{
    RCC_APB2ENR |= (1U << 4);      /* bật clock cho cổng GPIOC */
    GPIOC_CRH &= ~(0xFU << 20);    /* xóa 4 bit cấu hình của PC13 */
    GPIOC_CRH |=  (0x2U << 20);    /* đặt PC13 làm chân output */

    for (;;) {
        GPIOC_ODR ^= (1U << 13);   /* đảo PC13: LED sáng, rồi tắt */
        blink_count++;             /* đếm số lần đảo */
        delay(blink_delay);
    }
}
