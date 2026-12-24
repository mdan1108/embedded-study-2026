/* Cung chuc nang voi main_spl.c nhung goi qua Port va Dio kieu AUTOSAR MCAL */
#include "Port.h"
#include "Dio.h"
#include "debounce.h"

#define SYST_CSR  (*(volatile uint32 *)0xE000E010UL)
#define SYST_RVR  (*(volatile uint32 *)0xE000E014UL)
#define SYST_CVR  (*(volatile uint32 *)0xE000E018UL)

volatile uint32 g_ms;
volatile uint32 g_press_count;

void SysTick_Handler(void)
{
    g_ms++;
}

int main(void)
{
    debounce_t btn;
    uint32 last_ms = 0U;

    Port_Init(&Port_Config);
    SYST_RVR = 8000U - 1U;          /* 1 ms voi HSI 8 MHz */
    SYST_CVR = 0U;
    SYST_CSR = 7U;                  /* clock CPU, cho phep ngat, bat */
    debounce_init(&btn, 0U);

    for (;;) {
        if (g_ms != last_ms) {
            uint8 raw;
            last_ms = g_ms;
            raw = (Dio_ReadChannel(DioConf_DioChannel_Button) == STD_LOW) ? 1U : 0U;
            if (debounce_update(&btn, raw) != 0U) {
                g_press_count++;
                (void)Dio_FlipChannel(DioConf_DioChannel_Led);
            }
        }
    }
}
