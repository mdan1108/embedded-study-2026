/* Bang cau hinh: thuong do cong cu (DaVinci, EB tresos) sinh ra */
#include "Port.h"

static const Port_PinConfigType Port_Pins[] = {
    /* Pin  Direction      Mode               Pull           InitialLevel */
    {  0U,  PORT_PIN_IN,   PORT_PIN_MODE_DIO, PORT_PULL_UP,   STD_LOW  },  /* PA0 nut   */
    { 45U,  PORT_PIN_OUT,  PORT_PIN_MODE_DIO, PORT_PULL_NONE, STD_HIGH },  /* PC13 LED  */
};

const Port_ConfigType Port_Config = {
    Port_Pins,
    (uint8)(sizeof(Port_Pins) / sizeof(Port_Pins[0]))
};
