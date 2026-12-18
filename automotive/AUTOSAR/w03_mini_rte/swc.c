/* Code cua 4 SWC. Chi duoc goi API Rte_..., khong goi thang nhau. */
#include <stdio.h>
#include "Rte.h"
#include "sim.h"

void TempSensor_Run10ms(void)                 /* SWC cam bien: doc phan cung qua IoHwAb */
{
    (void)Rte_Write_TempSensor_CoolantTemp(IoHwAb_ReadCoolantTemp());
}

void FanCtrl_Run10ms(void)                    /* SWC ung dung: quyet dinh toc do quat */
{
    sint16 temp;
    uint8 duty;
    if (Rte_Read_FanCtrl_CoolantTemp(&temp) == RTE_E_OK) {
        if (temp > 950) {
            duty = 100U;
        } else if (temp > 850) {
            duty = 50U;
        } else {
            duty = 0U;
        }
    } else {
        duty = 100U;                          /* tin hieu loi: chay quat toi da */
    }
    (void)Rte_Write_FanCtrl_FanDuty(duty);
}

void FanAct_Run10ms(void)                     /* SWC co cau chap hanh: xuat PWM */
{
    uint8 duty;
    (void)Rte_Read_FanAct_FanDuty(&duty);
    IoHwAb_SetFanPwm(duty);
}

void FanDiag_Run100ms(void)                   /* SWC chan doan: doc nhiet do 2 lan */
{
    unsigned start = Sim_NowMs();
    sint16 t1;
    sint16 t2;
#ifdef RTE_IMPLICIT_FanDiag
    t1 = Rte_IRead_FanDiag_CoolantTemp();
    Os_SimulatePreemption();                  /* Task_10ms chen vao giua chung */
    t2 = Rte_IRead_FanDiag_CoolantTemp();
#else
    (void)Rte_Read_FanDiag_CoolantTemp(&t1);
    Os_SimulatePreemption();                  /* Task_10ms chen vao giua chung */
    (void)Rte_Read_FanDiag_CoolantTemp(&t2);
#endif
    printf("%4u ms  FanDiag: lan 1 = %d, lan 2 = %d  %s\n", start, t1, t2,
           (t1 == t2) ? "(nhat quan)" : "(KHONG nhat quan)");
}
