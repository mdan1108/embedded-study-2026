/* startup.c cho STM32F103C8 (W05): bang vector day du 16 exception + 43 ngat ngoai vi.
 * Moi handler la "weak alias" cua Default_Handler: file nao dinh nghia ham cung ten
 * (vi du EXTI0_IRQHandler trong mcal/Icu.c) thi ham do thay the. */
#include <stdint.h>

extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss, _estack;
int main(void);

void Reset_Handler(void);
void Default_Handler(void);

#define WEAK __attribute__((weak, alias("Default_Handler")))
void NMI_Handler(void) WEAK;
void HardFault_Handler(void) WEAK;
void MemManage_Handler(void) WEAK;
void BusFault_Handler(void) WEAK;
void UsageFault_Handler(void) WEAK;
void SVC_Handler(void) WEAK;
void DebugMon_Handler(void) WEAK;
void PendSV_Handler(void) WEAK;
void SysTick_Handler(void) WEAK;
void WWDG_IRQHandler(void) WEAK;
void PVD_IRQHandler(void) WEAK;
void TAMPER_IRQHandler(void) WEAK;
void RTC_IRQHandler(void) WEAK;
void FLASH_IRQHandler(void) WEAK;
void RCC_IRQHandler(void) WEAK;
void EXTI0_IRQHandler(void) WEAK;
void EXTI1_IRQHandler(void) WEAK;
void EXTI2_IRQHandler(void) WEAK;
void EXTI3_IRQHandler(void) WEAK;
void EXTI4_IRQHandler(void) WEAK;
void DMA1_Channel1_IRQHandler(void) WEAK;
void DMA1_Channel2_IRQHandler(void) WEAK;
void DMA1_Channel3_IRQHandler(void) WEAK;
void DMA1_Channel4_IRQHandler(void) WEAK;
void DMA1_Channel5_IRQHandler(void) WEAK;
void DMA1_Channel6_IRQHandler(void) WEAK;
void DMA1_Channel7_IRQHandler(void) WEAK;
void ADC1_2_IRQHandler(void) WEAK;
void USB_HP_CAN1_TX_IRQHandler(void) WEAK;
void USB_LP_CAN1_RX0_IRQHandler(void) WEAK;
void CAN1_RX1_IRQHandler(void) WEAK;
void CAN1_SCE_IRQHandler(void) WEAK;
void EXTI9_5_IRQHandler(void) WEAK;
void TIM1_BRK_IRQHandler(void) WEAK;
void TIM1_UP_IRQHandler(void) WEAK;
void TIM1_TRG_COM_IRQHandler(void) WEAK;
void TIM1_CC_IRQHandler(void) WEAK;
void TIM2_IRQHandler(void) WEAK;
void TIM3_IRQHandler(void) WEAK;
void TIM4_IRQHandler(void) WEAK;
void I2C1_EV_IRQHandler(void) WEAK;
void I2C1_ER_IRQHandler(void) WEAK;
void I2C2_EV_IRQHandler(void) WEAK;
void I2C2_ER_IRQHandler(void) WEAK;
void SPI1_IRQHandler(void) WEAK;
void SPI2_IRQHandler(void) WEAK;
void USART1_IRQHandler(void) WEAK;
void USART2_IRQHandler(void) WEAK;
void USART3_IRQHandler(void) WEAK;
void EXTI15_10_IRQHandler(void) WEAK;
void RTCAlarm_IRQHandler(void) WEAK;
void USBWakeUp_IRQHandler(void) WEAK;

__attribute__((section(".isr_vector"), used))
const uint32_t vector_table[16 + 43] = {
    (uint32_t)&_estack,             /* o 0: gia tri dau cua SP */
    (uint32_t)&Reset_Handler,       /* o 1 */
    (uint32_t)&NMI_Handler,         /* o 2 */
    (uint32_t)&HardFault_Handler,   /* o 3 */
    (uint32_t)&MemManage_Handler,
    (uint32_t)&BusFault_Handler,
    (uint32_t)&UsageFault_Handler,
    0, 0, 0, 0,                     /* o 7 den 10: de trong */
    (uint32_t)&SVC_Handler,         /* o 11 */
    (uint32_t)&DebugMon_Handler,
    0,                              /* o 13 */
    (uint32_t)&PendSV_Handler,      /* o 14 */
    (uint32_t)&SysTick_Handler,     /* o 15 */
    (uint32_t)&WWDG_IRQHandler,                  /* IRQ  0, o 16 */
    (uint32_t)&PVD_IRQHandler,                   /* IRQ  1, o 17 */
    (uint32_t)&TAMPER_IRQHandler,                /* IRQ  2, o 18 */
    (uint32_t)&RTC_IRQHandler,                   /* IRQ  3, o 19 */
    (uint32_t)&FLASH_IRQHandler,                 /* IRQ  4, o 20 */
    (uint32_t)&RCC_IRQHandler,                   /* IRQ  5, o 21 */
    (uint32_t)&EXTI0_IRQHandler,                 /* IRQ  6, o 22 */
    (uint32_t)&EXTI1_IRQHandler,                 /* IRQ  7, o 23 */
    (uint32_t)&EXTI2_IRQHandler,                 /* IRQ  8, o 24 */
    (uint32_t)&EXTI3_IRQHandler,                 /* IRQ  9, o 25 */
    (uint32_t)&EXTI4_IRQHandler,                 /* IRQ 10, o 26 */
    (uint32_t)&DMA1_Channel1_IRQHandler,         /* IRQ 11, o 27 */
    (uint32_t)&DMA1_Channel2_IRQHandler,         /* IRQ 12, o 28 */
    (uint32_t)&DMA1_Channel3_IRQHandler,         /* IRQ 13, o 29 */
    (uint32_t)&DMA1_Channel4_IRQHandler,         /* IRQ 14, o 30 */
    (uint32_t)&DMA1_Channel5_IRQHandler,         /* IRQ 15, o 31 */
    (uint32_t)&DMA1_Channel6_IRQHandler,         /* IRQ 16, o 32 */
    (uint32_t)&DMA1_Channel7_IRQHandler,         /* IRQ 17, o 33 */
    (uint32_t)&ADC1_2_IRQHandler,                /* IRQ 18, o 34 */
    (uint32_t)&USB_HP_CAN1_TX_IRQHandler,        /* IRQ 19, o 35 */
    (uint32_t)&USB_LP_CAN1_RX0_IRQHandler,       /* IRQ 20, o 36 */
    (uint32_t)&CAN1_RX1_IRQHandler,              /* IRQ 21, o 37 */
    (uint32_t)&CAN1_SCE_IRQHandler,              /* IRQ 22, o 38 */
    (uint32_t)&EXTI9_5_IRQHandler,               /* IRQ 23, o 39 */
    (uint32_t)&TIM1_BRK_IRQHandler,              /* IRQ 24, o 40 */
    (uint32_t)&TIM1_UP_IRQHandler,               /* IRQ 25, o 41 */
    (uint32_t)&TIM1_TRG_COM_IRQHandler,          /* IRQ 26, o 42 */
    (uint32_t)&TIM1_CC_IRQHandler,               /* IRQ 27, o 43 */
    (uint32_t)&TIM2_IRQHandler,                  /* IRQ 28, o 44 */
    (uint32_t)&TIM3_IRQHandler,                  /* IRQ 29, o 45 */
    (uint32_t)&TIM4_IRQHandler,                  /* IRQ 30, o 46 */
    (uint32_t)&I2C1_EV_IRQHandler,               /* IRQ 31, o 47 */
    (uint32_t)&I2C1_ER_IRQHandler,               /* IRQ 32, o 48 */
    (uint32_t)&I2C2_EV_IRQHandler,               /* IRQ 33, o 49 */
    (uint32_t)&I2C2_ER_IRQHandler,               /* IRQ 34, o 50 */
    (uint32_t)&SPI1_IRQHandler,                  /* IRQ 35, o 51 */
    (uint32_t)&SPI2_IRQHandler,                  /* IRQ 36, o 52 */
    (uint32_t)&USART1_IRQHandler,                /* IRQ 37, o 53 */
    (uint32_t)&USART2_IRQHandler,                /* IRQ 38, o 54 */
    (uint32_t)&USART3_IRQHandler,                /* IRQ 39, o 55 */
    (uint32_t)&EXTI15_10_IRQHandler,             /* IRQ 40, o 56 */
    (uint32_t)&RTCAlarm_IRQHandler,              /* IRQ 41, o 57 */
    (uint32_t)&USBWakeUp_IRQHandler,             /* IRQ 42, o 58 */
};

void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata) {              /* chep .data tu Flash sang RAM */
        *dst++ = *src++;
    }
    for (dst = &_sbss; dst < &_ebss; ) { /* xoa .bss ve 0 */
        *dst++ = 0;
    }
    (void)main();
    for (;;) { }
}

void Default_Handler(void)
{
    for (;;) { }                         /* ngat chua co handler rieng se ket o day */
}
