#ifndef DIO_H
#define DIO_H
#include "Std_Types.h"

typedef uint8 Dio_ChannelType;   /* cung cach danh so voi Port: cong * 16 + chan */
typedef uint8 Dio_LevelType;

#define DioConf_DioChannel_Button  ((Dio_ChannelType)0U)    /* PA0  */
#define DioConf_DioChannel_Probe   ((Dio_ChannelType)1U)    /* PA1, noi logic analyzer */
#define DioConf_DioChannel_Led     ((Dio_ChannelType)45U)   /* PC13 */

Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId);
void          Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level);
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId);

#endif
