#ifndef TRAFFIC_CONTROLLER_H
#define TRAFFIC_CONTROLLER_H

#include <stdint.h>
#include "road.h"
#include "tm1637.h"

extern TM1637_Handle htm1637[4];
extern uint16_t roadGreenTime[4];

/* Existing IR-based controller */
void Traffic_Control(Road roads[], uint8_t count);

/* New helper function */
uint8_t Any_IR_Triggered(Road roads[], uint8_t count);

/* Final hybrid controller */
void Traffic_Control_Hybrid(Road roads[], uint8_t count);

#endif
