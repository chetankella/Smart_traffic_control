#ifndef ROAD_H
#define ROAD_H

#include "ir_sensor.h"
#include "traffic_light.h"
#include "sound_sensor.h"

typedef enum {
    PRIORITY_LOW = 0,
    PRIORITY_MEDIUM,
    PRIORITY_HIGH
} Priority;

typedef struct {
    IR_Sensor ir1;
    IR_Sensor ir2;
    SOUND_Sensor ss1;
    TrafficLight light;
} Road;

void Road_Init(Road *road, IR_Sensor ir1, IR_Sensor ir2, SOUND_Sensor ss1, TrafficLight light);
Priority Road_GetPriority(Road *road);
void Road_Green(Road *road);
void Road_Red(Road *road);

#endif
