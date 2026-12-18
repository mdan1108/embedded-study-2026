#ifndef SIM_H
#define SIM_H
#include "Std_Types.h"
sint16 IoHwAb_ReadCoolantTemp(void);
void IoHwAb_SetFanPwm(uint8 duty);
void Os_SimulatePreemption(void);
unsigned Sim_NowMs(void);
#endif
