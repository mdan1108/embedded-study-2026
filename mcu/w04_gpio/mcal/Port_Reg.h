#ifndef PORT_REG_H
#define PORT_REG_H
#include "Std_Types.h"

/* Mot cong GPIO cua STM32F1: 7 thanh ghi 32 bit lien tiep (RM0008 muc 9.2) */
typedef struct {
    volatile uint32 CRL;    /* 0x00 cau hinh chan 0..7  */
    volatile uint32 CRH;    /* 0x04 cau hinh chan 8..15 */
    volatile uint32 IDR;    /* 0x08 doc muc chan       */
    volatile uint32 ODR;    /* 0x0C muc ra             */
    volatile uint32 BSRR;   /* 0x10 set/reset tung bit */
    volatile uint32 BRR;    /* 0x14 reset tung bit     */
    volatile uint32 LCKR;   /* 0x18 khoa cau hinh      */
} GpioRegs;

/* Gia tri 4 bit CNF:MODE cua mot chan (RM0008 muc 9.2.1) */
#define GPIO_CFG_IN_FLOAT     ((uint32)0x4U)   /* CNF=01 MODE=00 */
#define GPIO_CFG_IN_PULL      ((uint32)0x8U)   /* CNF=10 MODE=00 */
#define GPIO_CFG_OUT_PP_2MHZ  ((uint32)0x2U)   /* CNF=00 MODE=10 */
#define GPIO_CFG_AF_PP_2MHZ   ((uint32)0xAU)   /* CNF=10 MODE=10 */

#define GPIO_PORT(n)   ((GpioRegs *)(0x40010800U + ((uint32)(n) * 0x400U)))
#define RCC_APB2ENR_R  (*(volatile uint32 *)0x40021018U)

#endif
