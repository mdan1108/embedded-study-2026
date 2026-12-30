#include "Icu.h"

void App_ButtonNotification(void);    /* ung dung dinh nghia, trong main_irq.c */

static const Icu_ChannelConfigType Icu_Channels[] = {
    /* Line Port      Edge              Priority Notification */
    {  0U,  0U,      ICU_FALLING_EDGE,  2U,      &App_ButtonNotification },  /* PA0: nhan nut keo xuong GND */
};

const Icu_ConfigType Icu_Config = {
    Icu_Channels,
    (uint8)(sizeof(Icu_Channels) / sizeof(Icu_Channels[0]))
};
