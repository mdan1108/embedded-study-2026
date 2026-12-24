/* Bai 06: LED PC13 di theo nut PA0, chi dung thanh ghi */
#include <stdint.h>

#define RCC_APB2ENR  (*(volatile uint32_t *)0x40021018U)
#define GPIOA_CRL    (*(volatile uint32_t *)0x40010800U)
#define GPIOA_IDR    (*(volatile uint32_t *)0x40010808U)
#define GPIOA_ODR    (*(volatile uint32_t *)0x4001080CU)
#define GPIOC_CRH    (*(volatile uint32_t *)0x40011004U)
#define GPIOC_BSRR   (*(volatile uint32_t *)0x40011010U)
#define GPIOC_BRR    (*(volatile uint32_t *)0x40011014U)

#define IOPAEN   (1U << 2)
#define IOPCEN   (1U << 4)
#define PIN0     (1U << 0)
#define PIN13    (1U << 13)

volatile uint32_t g_button;    /* 1 khi dang nhan nut */

int main(void)
{
    RCC_APB2ENR |= IOPAEN | IOPCEN;      /* 1. bat clock GPIOA va GPIOC */

    GPIOA_CRL &= ~(0xFU << 0);           /* 2. PA0: xoa 4 bit cau hinh */
    GPIOA_CRL |=  (0x8U << 0);           /*    CNF=10 MODE=00: input pull */
    GPIOA_ODR |=  PIN0;                  /*    ODR0=1: chon pull-up */

    GPIOC_CRH &= ~(0xFU << 20);          /* 3. PC13: xoa 4 bit cau hinh */
    GPIOC_CRH |=  (0x2U << 20);          /*    output push-pull 2 MHz */
    GPIOC_BSRR = PIN13;                  /*    PC13=1: LED tat */

    for (;;) {
        g_button = ((GPIOA_IDR & PIN0) == 0U) ? 1U : 0U;  /* nhan = 0 V */
        if (g_button != 0U) {
            GPIOC_BRR = PIN13;           /* PC13=0: LED sang */
        } else {
            GPIOC_BSRR = PIN13;          /* PC13=1: LED tat */
        }
    }
}
