/* Bai 08 + 09 bang SPL: clock 72 MHz, nut PA0 qua EXTI0, SysTick 1 ms */
#include "stm32f10x.h"

volatile uint32_t g_ms;
volatile uint32_t g_irq_count;
volatile uint8_t  g_clock_ok;
RCC_ClocksTypeDef g_rcc_clocks;          /* SPL tinh san cac tan so tu RCC_CFGR */

static void Clock_Init72(void)
{
    RCC_DeInit();                                    /* ve trang thai sau reset: HSI */
    RCC_HSEConfig(RCC_HSE_ON);
    if (RCC_WaitForHSEStartUp() == SUCCESS) {        /* co gioi han HSE_STARTUP_TIMEOUT */
        FLASH_PrefetchBufferCmd(FLASH_PrefetchBuffer_Enable);
        FLASH_SetLatency(FLASH_Latency_2);           /* 2 wait state cho 72 MHz */
        RCC_HCLKConfig(RCC_SYSCLK_Div1);             /* AHB  72 MHz */
        RCC_PCLK2Config(RCC_HCLK_Div1);              /* APB2 72 MHz */
        RCC_PCLK1Config(RCC_HCLK_Div2);              /* APB1 36 MHz */
        RCC_PLLConfig(RCC_PLLSource_HSE_Div1, RCC_PLLMul_9);
        RCC_PLLCmd(ENABLE);
        while (RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET) { }
        RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
        while (RCC_GetSYSCLKSource() != 0x08U) { }   /* 0x08: SWS = PLL */
        g_clock_ok = 1U;
    }
}

void SysTick_Handler(void)
{
    g_ms++;
}

void EXTI0_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line0) != RESET) {
        EXTI_ClearITPendingBit(EXTI_Line0);          /* xoa co truoc */
        g_irq_count++;
        GPIOC->ODR ^= GPIO_Pin_13;                   /* dao LED */
    }
}

int main(void)
{
    GPIO_InitTypeDef gpio;
    EXTI_InitTypeDef exti;
    NVIC_InitTypeDef nvic;

    Clock_Init72();
    RCC_GetClocksFreq(&g_rcc_clocks);
    (void)SysTick_Config(g_rcc_clocks.HCLK_Frequency / 1000U);   /* 1 ms */

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO, ENABLE);

    gpio.GPIO_Pin   = GPIO_Pin_0;
    gpio.GPIO_Mode  = GPIO_Mode_IPU;
    gpio.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOA, &gpio);
    gpio.GPIO_Pin   = GPIO_Pin_13;
    gpio.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOC, &gpio);

    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource0);  /* EXTI0 <- PA0 */
    exti.EXTI_Line    = EXTI_Line0;
    exti.EXTI_Mode    = EXTI_Mode_Interrupt;
    exti.EXTI_Trigger = EXTI_Trigger_Falling;
    exti.EXTI_LineCmd = ENABLE;
    EXTI_Init(&exti);

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);  /* 2 bit preempt, 2 bit sub */
    nvic.NVIC_IRQChannel                   = EXTI0_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority        = 0;
    nvic.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&nvic);

    for (;;) {
        __WFI();
    }
}
