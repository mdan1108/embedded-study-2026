#include "Mcu.h"
#include "Mcu_Reg.h"

#ifndef MCU_HSE_TIMEOUT
#define MCU_HSE_TIMEOUT   0x500U     /* giong HSE_STARTUP_TIMEOUT cua SPL; doi bang EXTRA=-DMCU_HSE_TIMEOUT=... */
#endif
#define MCU_SWS_TIMEOUT   0x500U

volatile uint32 g_mcu_hse_wait;

Std_ReturnType Mcu_InitClock(Mcu_ClockType ClockSetting)
{
    Std_ReturnType ret = E_OK;

    if (ClockSetting == MCU_CLOCK_HSE_PLL_72MHZ) {
        uint32 n = 0U;
        uint32 cfgr;

        /* 1. Bat thach anh ngoai va cho no on dinh, co gioi han thoi gian */
        RCC->CR |= RCC_CR_HSEON;
        while (((RCC->CR & RCC_CR_HSERDY) == 0U) && (n < MCU_HSE_TIMEOUT)) {
            n++;
        }
        g_mcu_hse_wait = n;

        if ((RCC->CR & RCC_CR_HSERDY) == 0U) {
            RCC->CR &= ~RCC_CR_HSEON;        /* thach anh hong: tat di, van chay HSI */
            ret = E_NOT_OK;
        } else {
            /* 2. Flash cham hon CPU 72 MHz: phai cho 2 chu ky moi lan doc */
            FLASH_ACR = FLASH_ACR_PRFTBE | FLASH_ACR_LATENCY_2;

            /* 3. Bo chia va PLL: AHB /1, APB2 /1, APB1 /2 (APB1 toi da 36 MHz), HSE x9 */
            cfgr = RCC->CFGR;
            cfgr &= ~(((uint32)0xFU << RCC_CFGR_HPRE_POS) | ((uint32)0x7U << RCC_CFGR_PPRE1_POS) |
                      ((uint32)0x7U << RCC_CFGR_PPRE2_POS) | ((uint32)1U << RCC_CFGR_PLLSRC_POS) |
                      ((uint32)1U << RCC_CFGR_PLLXTPRE_POS) | ((uint32)0xFU << RCC_CFGR_PLLMUL_POS));
            cfgr |= ((uint32)0x4U << RCC_CFGR_PPRE1_POS)    /* 100: chia 2 */
                  | ((uint32)1U << RCC_CFGR_PLLSRC_POS)     /* PLL lay HSE */
                  | ((uint32)0x7U << RCC_CFGR_PLLMUL_POS);  /* 0111: nhan 9 */
            RCC->CFGR = cfgr;

            /* 4. Bat PLL. Viec cho PLL khoa la cua Mcu_GetPllStatus */
            RCC->CR |= RCC_CR_PLLON;
        }
    }
    return ret;
}

Mcu_PllStatusType Mcu_GetPllStatus(void)
{
    Mcu_PllStatusType st;
    if ((RCC->CR & RCC_CR_PLLON) == 0U) {
        st = MCU_PLL_STATUS_UNDEFINED;
    } else if ((RCC->CR & RCC_CR_PLLRDY) != 0U) {
        st = MCU_PLL_LOCKED;
    } else {
        st = MCU_PLL_UNLOCKED;
    }
    return st;
}

Std_ReturnType Mcu_DistributePllClock(void)
{
    Std_ReturnType ret = E_NOT_OK;

    if (Mcu_GetPllStatus() == MCU_PLL_LOCKED) {
        uint32 n = 0U;
        RCC->CFGR = (RCC->CFGR & ~((uint32)0x3U << RCC_CFGR_SW_POS)) | ((uint32)0x2U << RCC_CFGR_SW_POS);
        while ((((RCC->CFGR >> RCC_CFGR_SWS_POS) & 0x3U) != 0x2U) && (n < MCU_SWS_TIMEOUT)) {
            n++;                               /* doi phan cung bao "da chuyen sang PLL" */
        }
        if (((RCC->CFGR >> RCC_CFGR_SWS_POS) & 0x3U) == 0x2U) {
            ret = E_OK;
        }
    }
    return ret;
}

void Mcu_GetFreq(Mcu_FreqType *Freq)
{
    if (Freq != NULL_PTR) {
        Mcu_CalcFreq(RCC->CFGR, Freq);
    }
}
