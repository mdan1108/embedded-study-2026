#ifndef MCU_REG_H
#define MCU_REG_H
#include "Std_Types.h"

/* RCC cua STM32F1 (RM0008 muc 7.3), dia chi goc 0x40021000 */
typedef struct {
    volatile uint32 CR;        /* 0x00 bat/tat HSI, HSE, PLL va co "da san sang" */
    volatile uint32 CFGR;      /* 0x04 chon nguon SYSCLK, he so PLL, cac bo chia */
    volatile uint32 CIR;       /* 0x08 */
    volatile uint32 APB2RSTR;  /* 0x0C */
    volatile uint32 APB1RSTR;  /* 0x10 */
    volatile uint32 AHBENR;    /* 0x14 */
    volatile uint32 APB2ENR;   /* 0x18 bat clock GPIO, AFIO, USART1, TIM1... */
    volatile uint32 APB1ENR;   /* 0x1C bat clock TIM2-4, USART2-3, CAN... */
    volatile uint32 BDCR;      /* 0x20 */
    volatile uint32 CSR;       /* 0x24 nguyen nhan reset (Debug 3) */
} RccRegs;

#ifdef HOST_TEST
/* Chay tren may tinh: thanh ghi la mang trong RAM (xem test_clock.c) */
extern uint32 g_fake_rcc[10];
extern uint32 g_fake_flash_acr;
#define RCC        ((RccRegs *)(void *)g_fake_rcc)
#define FLASH_ACR  (*(volatile uint32 *)&g_fake_flash_acr)
#else
#define RCC        ((RccRegs *)0x40021000U)
#define FLASH_ACR  (*(volatile uint32 *)0x40022000U)  /* RM0008 muc 3.3.3 */
#endif

/* RCC_CR */
#define RCC_CR_HSION    ((uint32)1U << 0)
#define RCC_CR_HSEON    ((uint32)1U << 16)
#define RCC_CR_HSERDY   ((uint32)1U << 17)
#define RCC_CR_PLLON    ((uint32)1U << 24)
#define RCC_CR_PLLRDY   ((uint32)1U << 25)

/* RCC_CFGR: vi tri cac truong */
#define RCC_CFGR_SW_POS      0U    /* 2 bit: 00 HSI, 01 HSE, 10 PLL */
#define RCC_CFGR_SWS_POS     2U    /* 2 bit: phan cung bao nguon dang dung */
#define RCC_CFGR_HPRE_POS    4U    /* 4 bit: bo chia AHB   */
#define RCC_CFGR_PPRE1_POS   8U    /* 3 bit: bo chia APB1  */
#define RCC_CFGR_PPRE2_POS  11U    /* 3 bit: bo chia APB2  */
#define RCC_CFGR_PLLSRC_POS 16U    /* 1 bit: 0 HSI/2, 1 HSE */
#define RCC_CFGR_PLLXTPRE_POS 17U  /* 1 bit: HSE chia 2 truoc PLL */
#define RCC_CFGR_PLLMUL_POS 18U    /* 4 bit: 0000 x2 ... 0111 x9 */

/* FLASH_ACR */
#define FLASH_ACR_LATENCY_2  0x2U          /* 2 wait state khi 48 < SYSCLK <= 72 MHz */
#define FLASH_ACR_PRFTBE     ((uint32)1U << 4)     /* bat bo dem doc truoc */

#endif
