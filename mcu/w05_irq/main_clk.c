/* Bai 08: dat clock 72 MHz bang thanh ghi (qua driver Mcu), doc lai, tao song do duoc */
#include "Mcu.h"
#include "Port.h"
#include "Dio.h"
#include "Nvic_Reg.h"

volatile Mcu_FreqType g_clk;        /* xem bang GDB: print g_clk */
volatile uint8  g_clock_ok;         /* 1: dang chay PLL 72 MHz, 0: van HSI 8 MHz */
volatile uint32 g_ms;

void SysTick_Handler(void)
{
    g_ms++;
    (void)Dio_FlipChannel(DioConf_DioChannel_Probe);   /* PA1 dao moi 1 ms: song vuong 500 Hz */
}

int main(void)
{
    Mcu_FreqType f;
    uint32 last = 0U;
    uint32 wait = 0U;

    Port_Init(&Port_Config);

    g_clock_ok = 0U;
    if (Mcu_InitClock(MCU_CLOCK_HSE_PLL_72MHZ) == E_OK) {
        while ((Mcu_GetPllStatus() != MCU_PLL_LOCKED) && (wait < 0x500U)) {
            wait++;
        }
        if (Mcu_DistributePllClock() == E_OK) {
            g_clock_ok = 1U;
        }
    }

    Mcu_GetFreq(&f);              /* tinh lai tu RCC_CFGR, khong tin "so viet tay" */
    g_clk = f;

    SYST_RVR = (f.Hclk / 1000U) - 1U;   /* 1 ms theo dung clock dang chay */
    SYST_CVR = 0U;
    SYST_CSR = 7U;                       /* nguon HCLK, cho phep ngat, bat dem */

    for (;;) {
        if ((g_ms - last) >= 500U) {     /* LED PC13 doi trang thai moi 500 ms */
            last += 500U;
            (void)Dio_FlipChannel(DioConf_DioChannel_Led);
        }
    }
}
