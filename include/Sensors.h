#pragma once

#include "SystemState.h"

struct SensorState
{
    bool vehicle = false;
    bool obstruction = false;
    bool emergencyStop = false;
    int position = 0;
};

void readSensors(SensorState& sensor, int height, bool positionBroken);