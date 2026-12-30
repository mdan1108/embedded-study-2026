#ifndef STD_TYPES_H
#define STD_TYPES_H
#include <stdint.h>

typedef uint8_t  uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint8    Std_ReturnType;

#define E_OK      ((Std_ReturnType)0U)
#define E_NOT_OK  ((Std_ReturnType)1U)
#define STD_HIGH  ((uint8)1U)
#define STD_LOW   ((uint8)0U)
#define NULL_PTR  ((void *)0)

#endif
