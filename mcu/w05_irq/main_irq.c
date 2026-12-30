/* Bai 09: nut PA0 tao ngat EXTI0, SysTick 1 ms lam viec dinh ky, main ngu bang WFI */
#include "Mcu.h"
#include "Port.h"
#include "Dio.h"
#include "Icu.h"
#include "Nvic_Reg.h"
#include "irq_util.h"

#define DEBOUNCE_MS   50U     /* bo qua canh den trong 50 ms sau lan nhan duoc chap nhan */

volatile uint32 g_ms;             /* SysTick tang moi 1 ms */
volatile uint32 g_irq_count;      /* so lan ISR EXTI0 chay (ca canh doi) */
volatile uint32 g_press_count;    /* so lan nhan that, sau khi loc doi */
volatile uint32 g_last_press_ms;  /* thoi diem lan nhan gan nhat */
volatile uint8  g_event;          /* ISR bao cho main: "co lan nhan moi" */
volatile uint32 g_loops;          /* so vong lap main: so sanh co va khong co WFI */
volatile uint32 g_heartbeat;      /* viec dinh ky moi 500 ms */
volatile uint32 g_shown_count;    /* ban sao main doc ra, luon khop voi g_shown_at */
volatile uint32 g_shown_at;
volatile uint8  g_sim_press;      /* dat bang GDB: set var g_sim_press = 1 de gia lap mot lan nhan */

void SysTick_Handler(void)
{
    g_ms++;
}

/* Icu goi ham nay tu trong ISR: lam that ngan, chi ghi nhan roi tra ve */
void App_ButtonNotification(void)
{
    uint32 now = g_ms;
    g_irq_count++;
    if ((now - g_last_press_ms) >= DEBOUNCE_MS) {
        g_last_press_ms = now;
        g_press_count++;
        g_event = 1U;
    }
}

int main(void)
{
    Mcu_FreqType f;
    uint32 last_beat = 0U;

    Port_Init(&Port_Config);
    if (Mcu_InitClock(MCU_CLOCK_HSE_PLL_72MHZ) == E_OK) {
        while (Mcu_GetPllStatus() == MCU_PLL_UNLOCKED) { }
        (void)Mcu_DistributePllClock();
    }
    Mcu_GetFreq(&f);

    SCB_SHPR3 = (SCB_SHPR3 & 0x00FFFFFFU) | ((uint32)1U << 28);  /* SysTick uu tien 1 (cao hon nut: 2) */
    SYST_RVR = (f.Hclk / 1000U) - 1U;
    SYST_CVR = 0U;
    SYST_CSR = 7U;

    g_last_press_ms = (0xFFFFFFFFU - DEBOUNCE_MS) + 1U;  /* = "0 - 50": lan nhan dau tien (ke ca o ms thu 3) duoc nhan */
    Icu_Init(&Icu_Config);
    Icu_EnableNotification(IcuConf_IcuChannel_Button);

    for (;;) {
        g_loops++;

        if (g_sim_press != 0U) {
            g_sim_press = 0U;
            Icu_SimulateEdge(IcuConf_IcuChannel_Button);
        }

        if (g_event != 0U) {
            uint32 key = irq_save();         /* doc hai bien cung luc, khong de ISR chen giua */
            uint32 cnt = g_press_count;
            uint32 at  = g_last_press_ms;
            g_event = 0U;
            irq_restore(key);
            g_shown_count = cnt;
            g_shown_at    = at;
            (void)Dio_FlipChannel(DioConf_DioChannel_Led);
        }

        if ((g_ms - last_beat) >= 500U) {
            last_beat += 500U;
            g_heartbeat++;
            (void)Dio_FlipChannel(DioConf_DioChannel_Probe);  /* PA1: 1 Hz, thay bang logic analyzer */
        }

#ifndef NO_WFI
        cpu_wfi();                           /* ngu den ngat ke tiep (SysTick hoac nut) */
#endif
    }
}
