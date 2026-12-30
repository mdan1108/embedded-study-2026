#ifndef PORT_H
#define PORT_H
#include "Std_Types.h"

/* So hieu chan = cong * 16 + chan: PA0 = 0, PC13 = 2*16+13 = 45 */
typedef uint8 Port_PinType;

typedef enum {
    PORT_PIN_IN = 0,
    PORT_PIN_OUT
} Port_PinDirectionType;

typedef enum {
    PORT_PIN_MODE_DIO = 0,     /* GPIO thuong */
    PORT_PIN_MODE_ALT          /* alternate function (UART, SPI...), cac bai sau */
} Port_PinModeType;

typedef enum {
    PORT_PULL_NONE = 0,
    PORT_PULL_UP,
    PORT_PULL_DOWN
} Port_PullType;

typedef struct {
    Port_PinType          Pin;
    Port_PinDirectionType Direction;
    Port_PinModeType      Mode;
    Port_PullType         Pull;          /* chi dung cho input */
    uint8                 InitialLevel;  /* chi dung cho output */
} Port_PinConfigType;

typedef struct {
    const Port_PinConfigType *Pins;
    uint8                     NumPins;
} Port_ConfigType;

extern const Port_ConfigType Port_Config;   /* nam trong Port_Cfg.c */

void Port_Init(const Port_ConfigType *ConfigPtr);

#endif
