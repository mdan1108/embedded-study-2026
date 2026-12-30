/* Ban rut gon cua stm32f10x_conf.h cho W05: GPIO, RCC, EXTI, FLASH va misc (NVIC) */
#ifndef STM32F10X_CONF_H
#define STM32F10X_CONF_H

#include "stm32f10x_exti.h"
#include "stm32f10x_flash.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"
#include "misc.h"

#ifdef USE_FULL_ASSERT
  #define assert_param(expr) ((expr) ? (void)0 : assert_failed((uint8_t *)__FILE__, __LINE__))
  void assert_failed(uint8_t *file, uint32_t line);
#else
  #define assert_param(expr) ((void)0)
#endif

#endif
