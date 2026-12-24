/* Debug 1: chuong trinh co mot bug cai san. LED nhay theo chu ky g_blink_ms,
 * dong thoi luu 16 mau gan nhat cua nut nhan de xem lai khi debug.
 * Trieu chung: sau vai giay LED nhay nhanh hon, du khong ai sua g_blink_ms. */
#include "Port.h"
#include "Dio.h"

#define SYST_CSR  (*(volatile uint32 *)0xE000E010U)
#define SYST_RVR  (*(volatile uint32 *)0xE000E014U)
#define SYST_CVR  (*(volatile uint32 *)0xE000E018U)

#define HISTORY_LEN  16U

volatile uint32 g_ms;
uint8  g_history[HISTORY_LEN];   /* 16 mau gan nhat cua nut */
uint32 g_blink_ms;               /* chu ky dao LED, dat bang 500 trong main */
static uint32 s_idx;

void SysTick_Handler(void)
{
    g_ms++;
}

static void history_add(uint8 raw)
{
    g_history[s_idx] = raw;
    s_idx++;
    if (s_idx > HISTORY_LEN) {
        s_idx = 0U;
    }
}

int main(void)
{
    uint32 last_ms = 0U;
    uint32 last_toggle = 0U;

    Port_Init(&Port_Config);
    g_blink_ms = 500U;
    SYST_RVR = 8000U - 1U;
    SYST_CVR = 0U;
    SYST_CSR = 7U;

    for (;;) {
        if (g_ms != last_ms) {
            last_ms = g_ms;
            history_add((Dio_ReadChannel(DioConf_DioChannel_Button) == STD_LOW) ? 1U : 0U);
            if ((last_ms - last_toggle) >= g_blink_ms) {
                last_toggle = last_ms;
                (void)Dio_FlipChannel(DioConf_DioChannel_Led);
            }
        }
    }
}
