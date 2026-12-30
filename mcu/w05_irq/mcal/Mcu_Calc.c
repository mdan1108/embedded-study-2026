/* Tinh tan so tu gia tri thanh ghi RCC_CFGR, theo so do clock tree (RM0008 hinh 8) */
#include "Mcu.h"
#include "Mcu_Reg.h"

/* HPRE: 0xxx khong chia; 1000 /2, 1001 /4, ... 1111 /512 (bo qua /32) */
static uint32 ahb_shift(uint32 hpre)
{
    static const uint8 tab[8] = { 1U, 2U, 3U, 4U, 6U, 7U, 8U, 9U };
    return ((hpre & 0x8U) != 0U) ? (uint32)tab[hpre & 0x7U] : 0U;
}

/* PPRE: 0xx khong chia; 100 /2, 101 /4, 110 /8, 111 /16 */
static uint32 apb_shift(uint32 ppre)
{
    return ((ppre & 0x4U) != 0U) ? ((ppre & 0x3U) + 1U) : 0U;
}

void Mcu_CalcFreq(uint32 Cfgr, Mcu_FreqType *Freq)
{
    uint32 sws   = (Cfgr >> RCC_CFGR_SWS_POS) & 0x3U;
    uint32 hpre  = (Cfgr >> RCC_CFGR_HPRE_POS) & 0xFU;
    uint32 ppre1 = (Cfgr >> RCC_CFGR_PPRE1_POS) & 0x7U;
    uint32 ppre2 = (Cfgr >> RCC_CFGR_PPRE2_POS) & 0x7U;
    uint32 sys;

    if (sws == 1U) {
        sys = MCU_HSE_HZ;
    } else if (sws == 2U) {
        uint32 mul = ((Cfgr >> RCC_CFGR_PLLMUL_POS) & 0xFU) + 2U;  /* 0000 nghia la x2 */
        uint32 in;
        if (mul > 16U) {
            mul = 16U;                         /* 1110 va 1111 deu la x16 */
        }
        if (((Cfgr >> RCC_CFGR_PLLSRC_POS) & 1U) == 0U) {
            in = MCU_HSI_HZ / 2U;              /* PLL lay HSI/2 */
        } else if (((Cfgr >> RCC_CFGR_PLLXTPRE_POS) & 1U) != 0U) {
            in = MCU_HSE_HZ / 2U;
        } else {
            in = MCU_HSE_HZ;
        }
        sys = in * mul;
    } else {
        sys = MCU_HSI_HZ;
    }

    Freq->Sysclk  = sys;
    Freq->Hclk    = sys >> ahb_shift(hpre);
    Freq->Pclk1   = Freq->Hclk >> apb_shift(ppre1);
    Freq->Pclk2   = Freq->Hclk >> apb_shift(ppre2);
    Freq->TimClk1 = (apb_shift(ppre1) == 0U) ? Freq->Pclk1 : (Freq->Pclk1 * 2U);
    Freq->TimClk2 = (apb_shift(ppre2) == 0U) ? Freq->Pclk2 : (Freq->Pclk2 * 2U);
}

/* Gia tri USART_BRR = Pclk / Baud, lam tron (RM0008 muc 27.3.4) */
uint32 Mcu_UartBrr(uint32 Pclk, uint32 Baud)
{
    return (Pclk + (Baud / 2U)) / Baud;
}
