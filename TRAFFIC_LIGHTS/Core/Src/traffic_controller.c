#include "traffic_controller.h"
#include "mock_traffic.h"
#include "tm1637.h"
#include "stm32h5xx_hal.h"


static int8_t currentGreenRoad = -1;





int8_t Get_Ambulance_Road(Road roads[], uint8_t count)
{
    for (uint8_t i = 0; i < count; i++) {
        if (SOUND_IsTriggered(&roads[i].ss1)) {
            return i;   // ambulance detected on this road
        }
    }
    return -1;          // no ambulance
}

uint8_t Any_IR_Triggered(Road roads[], uint8_t count)
{
    for (uint8_t i = 0; i < count; i++) {
        if (IR_IsTriggered(&roads[i].ir1) ||
            IR_IsTriggered(&roads[i].ir2)) {
            return 1;   // At least one IR triggered
        }
    }
    return 0;           // No IR triggered
}


void Smart_Delay_With_Emergency(Road roads[], uint8_t count, uint32_t delay_ms)
{
    uint32_t elapsed = 0;

    while (elapsed < delay_ms)
     {
        // 🚑 Check ambulance continuously
        if (Get_Ambulance_Road(roads, count) != -1) {
            return;  // immediately exit delay
        }

        // 🚦 Check IR traffic also


        HAL_Delay(50);   // small slice
        elapsed += 50;
    }
}



void Traffic_Yellow_Transition(Road roads[], uint8_t count, int8_t currentGreen)
{
    if (currentGreen < 0) return;   // no previous road

    // Turn current green road to YELLOW
    Light_Yellow(&roads[currentGreen].light);

    // Short yellow duration
    Smart_Delay_With_Emergency(roads, count, 5000);  // 2 seconds yellow

    // After yellow, make it RED
    Road_Red(&roads[currentGreen]);
}


void Traffic_Control(Road roads[], uint8_t count) {
    uint8_t selected;
    Priority highest = PRIORITY_LOW;

    for (uint8_t i = 0; i < count; i++) {
        Priority p = Road_GetPriority(&roads[i]);
        if (p > highest) {
            highest = p;
            selected = i;
        }
    }

    Traffic_Yellow_Transition(roads, count, currentGreenRoad);

    for (uint8_t i = 0; i < count; i++) {
        Road_Red(&roads[i]);
    }

    HAL_Delay(500);   // safety clearance

    Road_Green(&roads[selected]);
    currentGreenRoad = selected;

    TM1637_Countdown(&htm1637[selected], roadGreenTime[selected]);
    Smart_Delay_With_Emergency(roads, count, 5000);  // green duration
}


void Traffic_Control_Hybrid(Road roads[], uint8_t count)
{



    // 🚑 EMERGENCY OVERRIDE (HIGHEST PRIORITY)
    int8_t ambulanceRoad = Get_Ambulance_Road(roads, count);

    if (ambulanceRoad != -1) {

    	Traffic_Yellow_Transition(roads, count, currentGreenRoad);
        for (uint8_t i = 0; i < count; i++) {
            Road_Red(&roads[i]);
        }

        HAL_Delay(500);

        Road_Green(&roads[ambulanceRoad]);
        currentGreenRoad = ambulanceRoad;


        TM1637_Countdown(&htm1637[ambulanceRoad],
                         roadGreenTime[ambulanceRoad]);
        Smart_Delay_With_Emergency(roads, count, 5000);
        return;
    }

    /* CASE 1: IR sensors active → IR-based control */
    if (Any_IR_Triggered(roads, count)) {
        Traffic_Control(roads, count);
        return;
    }

    /* CASE 2: No IR triggered → ESP32-CAM mock data */
    TrafficData data[4];

       Generate_Mock_TrafficData(data, count);
    Sort_TrafficData_Descending(data, count);

    uint8_t selectedRoad = data[0].roadIndex;

    Traffic_Yellow_Transition(roads, count, currentGreenRoad);

    for (uint8_t i = 0; i < count; i++) {
        Road_Red(&roads[i]);
    }

    HAL_Delay(500);

    Road_Green(&roads[selectedRoad]);
    currentGreenRoad = selectedRoad;

    TM1637_Countdown(&htm1637[selectedRoad],
                     roadGreenTime[selectedRoad]);

    Smart_Delay_With_Emergency(roads, count, 5000);
}
