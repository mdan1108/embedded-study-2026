#include "Port.h"
#include "Port_Reg.h"

static void Port_InitPin(const Port_PinConfigType *pc)
{
    uint32 port  = (uint32)pc->Pin >> 4U;      /* PC13 = 45: cong 2 (C)  */
    uint32 pin   = (uint32)pc->Pin & 0xFU;    /*            chan 13     */
    uint32 shift = (pin & 7U) * 4U;          /* 4 bit cau hinh moi chan */
    uint32 bits;
    GpioRegs *gpio = GPIO_PORT(port);
    volatile uint32 *cr = (pin < 8U) ? &gpio->CRL : &gpio->CRH;

    /* Tren AUTOSAR that, bat clock la viec cua driver Mcu; o day lam luon */
    RCC_APB2ENR_R |= (1U << (2U + port));    /* IOPAEN la bit 2 */

    if (pc->Direction == PORT_PIN_OUT) {
        bits = (pc->Mode == PORT_PIN_MODE_ALT) ? GPIO_CFG_AF_PP_2MHZ : GPIO_CFG_OUT_PP_2MHZ;
        if (pc->InitialLevel == STD_HIGH) {
            gpio->BSRR = (1U << pin);
        } else {
            gpio->BRR = (1U << pin);
        }
    } else if (pc->Pull == PORT_PULL_NONE) {
        bits = GPIO_CFG_IN_FLOAT;
    } else {
        bits = GPIO_CFG_IN_PULL;     /* ODR chon pull-up hay pull-down */
        if (pc->Pull == PORT_PULL_UP) {
            gpio->BSRR = (1U << pin);
        } else {
            gpio->BRR = (1U << pin);
        }
    }
    *cr = (*cr & ~(0xFU << shift)) | (bits << shift);   /* mot lan ghi */
}

void Port_Init(const Port_ConfigType *ConfigPtr)
{
    if (ConfigPtr != NULL_PTR) {     /* AUTOSAR: NULL thi bao PORT_E_INIT_FAILED cho Det */
        uint8 i;
        for (i = 0U; i < ConfigPtr->NumPins; i++) {
            Port_InitPin(&ConfigPtr->Pins[i]);
        }
    }
}
