/* Mo phong OS va phan cung: moi vong lap la 1 ms */
#include <stdio.h>
#include "Rte.h"
#include "sim.h"

static unsigned now_ms;
static sint16 plant_temp = 800;               /* 80.0 do C, don vi 0.1 do */
static uint8 last_duty = 255U;

unsigned Sim_NowMs(void) { return now_ms; }

sint16 IoHwAb_ReadCoolantTemp(void) { return plant_temp; }

void IoHwAb_SetFanPwm(uint8 duty)
{
    if (duty != last_duty) {
        printf("%4u ms  FanAct: PWM quat = %3u %%  (nhiet do that %d)\n", now_ms, duty, plant_temp);
        last_duty = duty;
    }
}

void Os_SimulatePreemption(void)
{
    /* Gia lap: dong ho chay toi moc 10 ms ke tiep, Task_10ms (uu tien cao) chen vao */
    now_ms = ((now_ms / 10U) + 1U) * 10U;
    plant_temp += 5;
    Task_10ms();
}

int main(void)
{
    for (now_ms = 0U; now_ms <= 400U; now_ms++) {
        if ((now_ms % 10U) == 0U) {
            plant_temp += 5;                  /* nuoc nong them 0.5 do moi 10 ms */
            Task_10ms();
        }
        if ((now_ms % 100U) == 55U) {          /* lech 5 ms de thay preemption */
            Task_100ms();
        }
    }
    return 0;
}
