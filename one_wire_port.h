#ifndef __ONE_WIRE_PORT_H__
#define __ONE_WIRE_PORT_H__

#include"main.h"
#include "tim.h"
#define WIRE_LINE_UP()          LL_GPIO_SetOutputPin(GPIOB, LL_GPIO_PIN_10)
#define WIRE_LINE_DOWN()        LL_GPIO_ResetOutputPin(GPIOB, LL_GPIO_PIN_10)
#define WIRE_LINE_GET_STATE()   LL_GPIO_IsInputPinSet(GPIOB, LL_GPIO_PIN_10)
#define WIRE_WAIT_US(US)        delay_us(US)
#endif
