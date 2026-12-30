#ifndef NVIC_REG_H
#define NVIC_REG_H
#include "Std_Types.h"

/* NVIC va SysTick nam trong loi Cortex-M3 (PM0056 chuong 4), giong nhau tren moi chip M3 */
#define NVIC_ISER(n)   (*(volatile uint32 *)(0xE000E100U + (4U * (uint32)(n))))  /* bat ngat */
#define NVIC_ICER(n)   (*(volatile uint32 *)(0xE000E180U + (4U * (uint32)(n))))  /* tat ngat */
#define NVIC_ISPR(n)   (*(volatile uint32 *)(0xE000E200U + (4U * (uint32)(n))))  /* dat pending */
#define NVIC_ICPR(n)   (*(volatile uint32 *)(0xE000E280U + (4U * (uint32)(n))))  /* xoa pending */
#define NVIC_IABR(n)   (*(volatile uint32 *)(0xE000E300U + (4U * (uint32)(n))))  /* dang chay */
#define NVIC_IPR_B(irq) (*(volatile uint8 *)(0xE000E400U + (uint32)(irq)))      /* 1 byte uu tien */
#define NVIC_STIR      (*(volatile uint32 *)0xE000EF00U)  /* ghi so IRQ de kich ngat bang phan mem */

#define SCB_ICSR       (*(volatile uint32 *)0xE000ED04U)
#define SCB_AIRCR      (*(volatile uint32 *)0xE000ED0CU)
#define SCB_SHPR3      (*(volatile uint32 *)0xE000ED20U)  /* byte cao nhat: uu tien SysTick */

#define SYST_CSR       (*(volatile uint32 *)0xE000E010U)
#define SYST_RVR       (*(volatile uint32 *)0xE000E014U)
#define SYST_CVR       (*(volatile uint32 *)0xE000E018U)

#endif
