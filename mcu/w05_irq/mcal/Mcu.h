#ifndef MCU_H
#define MCU_H
#include "Std_Types.h"

/* Driver Mcu kieu AUTOSAR MCAL: cau hinh clock. Ten ham giong chuan AUTOSAR
 * (Mcu_InitClock, Mcu_GetPllStatus, Mcu_DistributePllClock), ban rut gon. */

typedef enum {
    MCU_CLOCK_HSI_8MHZ = 0,        /* mac dinh sau reset */
    MCU_CLOCK_HSE_PLL_72MHZ        /* thach anh 8 MHz x 9 = 72 MHz */
} Mcu_ClockType;

typedef enum {
    MCU_PLL_LOCKED = 0,
    MCU_PLL_UNLOCKED,
    MCU_PLL_STATUS_UNDEFINED
} Mcu_PllStatusType;

typedef struct {
    uint32 Sysclk;     /* clock cua loi CPU truoc bo chia AHB */
    uint32 Hclk;       /* AHB: CPU, SysTick, DMA, bo nho */
    uint32 Pclk1;      /* APB1 (toi da 36 MHz): USART2-3, CAN, I2C, TIM2-4 */
    uint32 Pclk2;      /* APB2 (toi da 72 MHz): GPIO, USART1, ADC, TIM1 */
    uint32 TimClk1;    /* clock vao TIM2-4: Pclk1, nhan 2 neu bo chia APB1 khac 1 */
    uint32 TimClk2;    /* clock vao TIM1: Pclk2, nhan 2 neu bo chia APB2 khac 1 */
} Mcu_FreqType;

#define MCU_HSI_HZ  8000000U
#define MCU_HSE_HZ  8000000U     /* thach anh tren Blue Pill */

extern volatile uint32 g_mcu_hse_wait;   /* so vong da cho HSERDY, de xem bang GDB */

Std_ReturnType    Mcu_InitClock(Mcu_ClockType ClockSetting);
Mcu_PllStatusType Mcu_GetPllStatus(void);
Std_ReturnType    Mcu_DistributePllClock(void);
void              Mcu_GetFreq(Mcu_FreqType *Freq);

/* Ham thuan (khong dung thanh ghi), nam trong Mcu_Calc.c, thu duoc tren may tinh */
void   Mcu_CalcFreq(uint32 Cfgr, Mcu_FreqType *Freq);
uint32 Mcu_UartBrr(uint32 Pclk, uint32 Baud);

#endif
