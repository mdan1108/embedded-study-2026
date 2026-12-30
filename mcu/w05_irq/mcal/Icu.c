#include "Icu.h"
#include "Nvic_Reg.h"

/* EXTI (RM0008 muc 10.3), goc 0x40010400; AFIO (muc 9.4), goc 0x40010000 */
typedef struct {
    volatile uint32 IMR;     /* 0x00 cho phep ngat tung duong  */
    volatile uint32 EMR;     /* 0x04 cho phep su kien          */
    volatile uint32 RTSR;    /* 0x08 bat canh len              */
    volatile uint32 FTSR;    /* 0x0C bat canh xuong            */
    volatile uint32 SWIER;   /* 0x10 kich bang phan mem        */
    volatile uint32 PR;      /* 0x14 co pending: ghi 1 de xoa  */
} ExtiRegs;

#ifndef ICU_EXTI_BASE
#define ICU_EXTI_BASE 0x40010400U     /* STM32F1. Ban kiem thu tren QEMU F4 doi thanh 0x40013C00 */
#endif
#define EXTI          ((ExtiRegs *)ICU_EXTI_BASE)
#define AFIO_EXTICR1  (*(volatile uint32 *)0x40010008U)   /* chon cong cho EXTI0..3 */
#define AFIO_EXTICR2  (*(volatile uint32 *)0x4001000CU)   /* EXTI4..7 */
#define RCC_APB2ENR   (*(volatile uint32 *)0x40021018U)
#define RCC_APB2ENR_AFIOEN  1U

static const Icu_ConfigType *Icu_Cfg = NULL_PTR;

/* So IRQ cua EXTI0..4 la 6..10 (RM0008 bang 63) */
static uint32 Icu_IrqOfLine(uint32 line)
{
    return 6U + line;
}

void Icu_SetActivationCondition(Icu_ChannelType Channel, Icu_ActivationType Activation)
{
    if ((Icu_Cfg != NULL_PTR) && (Channel < Icu_Cfg->NumChannels)) {
        uint32 m = 1U << Icu_Cfg->Channels[Channel].Line;
        if (Activation == ICU_RISING_EDGE) {
            EXTI->RTSR |= m;
            EXTI->FTSR &= ~m;
        } else if (Activation == ICU_FALLING_EDGE) {
            EXTI->RTSR &= ~m;
            EXTI->FTSR |= m;
        } else {
            EXTI->RTSR |= m;
            EXTI->FTSR |= m;
        }
    }
}

void Icu_Init(const Icu_ConfigType *ConfigPtr)
{
    if (ConfigPtr != NULL_PTR) {
        uint8 i;
        Icu_Cfg = ConfigPtr;
        RCC_APB2ENR |= RCC_APB2ENR_AFIOEN;          /* AFIO giu bang chon cong cho EXTI */
        for (i = 0U; i < ConfigPtr->NumChannels; i++) {
            const Icu_ChannelConfigType *c = &ConfigPtr->Channels[i];
            uint32 line  = c->Line;
            uint32 shift = (line & 3U) * 4U;
            volatile uint32 *exticr = (line < 4U) ? &AFIO_EXTICR1 : &AFIO_EXTICR2;
            uint32 irq = Icu_IrqOfLine(line);

            *exticr = (*exticr & ~((uint32)0xFU << shift)) | ((uint32)c->Port << shift);
            Icu_SetActivationCondition(i, c->Edge);
            EXTI->PR = 1U << line;                      /* xoa co cu, neu co */
            NVIC_IPR_B(irq) = (uint8)(c->Priority << 4U); /* STM32 chi dung 4 bit cao */
            NVIC_ICPR(irq >> 5U) = 1U << (irq & 31U);
            NVIC_ISER(irq >> 5U) = 1U << (irq & 31U);   /* NVIC cho phep IRQ nay */
        }
    }
}

void Icu_EnableNotification(Icu_ChannelType Channel)
{
    if ((Icu_Cfg != NULL_PTR) && (Channel < Icu_Cfg->NumChannels)) {
        EXTI->IMR |= 1U << Icu_Cfg->Channels[Channel].Line;   /* mo cong EXTI */
    }
}

void Icu_DisableNotification(Icu_ChannelType Channel)
{
    if ((Icu_Cfg != NULL_PTR) && (Channel < Icu_Cfg->NumChannels)) {
        EXTI->IMR &= ~((uint32)1U << Icu_Cfg->Channels[Channel].Line);
    }
}

/* Ham phuc vu kiem thu (khong co trong chuan AUTOSAR): gia lap mot canh xung.
 * SWIER lam EXTI dat co PR nhu co canh that; STIR kich thang IRQ trong NVIC.
 * Can ca hai vi QEMU khong mo phong EXTI, con chip that va Wokwi thi co. */
void Icu_SimulateEdge(Icu_ChannelType Channel)
{
    if ((Icu_Cfg != NULL_PTR) && (Channel < Icu_Cfg->NumChannels)) {
        uint32 line = Icu_Cfg->Channels[Channel].Line;
        EXTI->SWIER = 1U << line;
        NVIC_STIR = Icu_IrqOfLine(line);
    }
}

/* ISR chung: xoa co TRUOC roi moi bao cho ung dung */
static void Icu_Isr(uint32 line)
{
    uint8 i;
#ifndef ICU_BUG_FORGET_CLEAR
    EXTI->PR = 1U << line;     /* ghi 1 de xoa; quen dong nay la ISR chay mai */
#endif
    if (Icu_Cfg != NULL_PTR) {
        for (i = 0U; i < Icu_Cfg->NumChannels; i++) {
            if ((Icu_Cfg->Channels[i].Line == line) && (Icu_Cfg->Channels[i].Notification != NULL_PTR)) {
                Icu_Cfg->Channels[i].Notification();
            }
        }
    }
}

void EXTI0_IRQHandler(void);
void EXTI0_IRQHandler(void)
{
    Icu_Isr(0U);
}
