/* Bai 07: moi lan nhan nut PA0 thi dao LED PC13, dung SPL va chong doi */
#include "stm32f10x.h"
#include "debounce.h"

volatile uint32_t g_ms;            /* tang 1 moi ms trong SysTick_Handler */
volatile uint32_t g_press_count;   /* so lan nhan da chong doi */
volatile uint32_t g_assert_line;   /* dong bi assert, 0 = chua loi */

void SysTick_Handler(void)
{
    g_ms++;
}

static void gpio_setup(void)
{
    GPIO_InitTypeDef gpio;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC, ENABLE);

    gpio.GPIO_Pin   = GPIO_Pin_0;
    gpio.GPIO_Mode  = GPIO_Mode_IPU;           /* input, pull-up */
    gpio.GPIO_Speed = GPIO_Speed_2MHz;         /* input bo qua truong nay */
    GPIO_Init(GPIOA, &gpio);

    gpio.GPIO_Pin   = GPIO_Pin_13;
    gpio.GPIO_Mode  = GPIO_Mode_Out_PP;        /* output push-pull */
    gpio.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOC, &gpio);

    GPIO_SetBits(GPIOC, GPIO_Pin_13);          /* LED tat */
}

int main(void)
{
    debounce_t btn;
    uint32_t last_ms = 0U;

    gpio_setup();
    (void)SysTick_Config(8000U);               /* HSI 8 MHz / 8000 = 1 kHz */
    debounce_init(&btn, 0U);

    for (;;) {
        if (g_ms != last_ms) {                 /* moi 1 ms chay mot lan */
            uint8_t raw;
            last_ms = g_ms;
            raw = (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) == Bit_RESET) ? 1U : 0U;
            if (debounce_update(&btn, raw) != 0U) {
                g_press_count++;
                if (GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_13) == Bit_SET) {
                    GPIO_ResetBits(GPIOC, GPIO_Pin_13);   /* LED sang */
                } else {
                    GPIO_SetBits(GPIOC, GPIO_Pin_13);     /* LED tat */
                }
            }
        }
    }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
    (void)file;
    g_assert_line = line;
    for (;;) { }
}
#endif
