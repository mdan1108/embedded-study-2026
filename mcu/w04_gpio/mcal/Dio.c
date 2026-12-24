#include "Dio.h"
#include "Port_Reg.h"

/* Tach so hieu kenh thanh cong va chan, lam tren uint32 de khong tron kieu */
#define DIO_PORT(ch)  ((uint32)(ch) >> 4U)          /* chia 16 */
#define DIO_MASK(ch)  (1U << ((uint32)(ch) & 0xFU)) /* 1 << (ch % 16) */

Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId)
{
    const GpioRegs *gpio = GPIO_PORT(DIO_PORT(ChannelId));
    return ((gpio->IDR & DIO_MASK(ChannelId)) != 0U) ? STD_HIGH : STD_LOW;
}

void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level)
{
    GpioRegs *gpio = GPIO_PORT(DIO_PORT(ChannelId));
    if (Level == STD_HIGH) {
        gpio->BSRR = DIO_MASK(ChannelId);   /* mot lan ghi, khong doc-sua-ghi */
    } else {
        gpio->BRR = DIO_MASK(ChannelId);
    }
}

Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId)
{
    const GpioRegs *gpio = GPIO_PORT(DIO_PORT(ChannelId));
    Dio_LevelType now = ((gpio->ODR & DIO_MASK(ChannelId)) != 0U) ? STD_LOW : STD_HIGH;
    Dio_WriteChannel(ChannelId, now);
    return now;
}
