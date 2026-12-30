#ifndef ICU_H
#define ICU_H
#include "Std_Types.h"

/* Driver Icu kieu AUTOSAR MCAL, ban rut gon: chi dung EXTI de bao "co canh xung".
 * AUTOSAR goi day la che do ICU_MODE_SIGNAL_EDGE_DETECT. */

typedef uint8 Icu_ChannelType;
typedef void (*Icu_NotifyFuncType)(void);

typedef enum {
    ICU_RISING_EDGE = 0,
    ICU_FALLING_EDGE,
    ICU_BOTH_EDGES
} Icu_ActivationType;

typedef struct {
    uint8               Line;          /* duong EXTI 0..4 (cac duong co IRQ rieng) */
    uint8               Port;          /* 0 = GPIOA, 1 = GPIOB, 2 = GPIOC */
    Icu_ActivationType  Edge;
    uint8               Priority;      /* 0..15, so nho hon uu tien cao hon */
    Icu_NotifyFuncType  Notification; /* goi tu trong ISR */
} Icu_ChannelConfigType;

typedef struct {
    const Icu_ChannelConfigType *Channels;
    uint8                        NumChannels;
} Icu_ConfigType;

#define IcuConf_IcuChannel_Button  ((Icu_ChannelType)0U)

extern const Icu_ConfigType Icu_Config;      /* trong Icu_Cfg.c */

void Icu_Init(const Icu_ConfigType *ConfigPtr);
void Icu_SetActivationCondition(Icu_ChannelType Channel, Icu_ActivationType Activation);
void Icu_EnableNotification(Icu_ChannelType Channel);
void Icu_DisableNotification(Icu_ChannelType Channel);
void Icu_SimulateEdge(Icu_ChannelType Channel);   /* chi de kiem thu */

#endif
