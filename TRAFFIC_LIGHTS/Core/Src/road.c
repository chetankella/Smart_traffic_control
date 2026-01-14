#include "road.h"

void Road_Init(Road *road, IR_Sensor ir1, IR_Sensor ir2,SOUND_Sensor ss1, TrafficLight light) {
    road->ir1 = ir1;
    road->ir2 = ir2;
    road->ss1 = ss1;
    road->light = light;
}

Priority Road_GetPriority(Road *road) {
    if (IR_IsTriggered(&road->ir2))
    	if (IR_IsTriggered(&road->ir1))
    		return PRIORITY_HIGH;
    else if (IR_IsTriggered(&road->ir1))
        return PRIORITY_MEDIUM;
    else
        return PRIORITY_LOW;
}


void Road_Green(Road *road) {
    Light_Green(&road->light);
}

void Road_Red(Road *road) {
    Light_Red(&road->light);
}
