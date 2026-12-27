#pragma once

#include "Sensors.h"
#include <string>

struct Barrier
{
    BarrierState state = BarrierState::CLOSED;

    SensorState sensor;

    MotorCommand command = MotorCommand::STOP;
    MotorFeedback feedback = MotorFeedback::STILL;

    int height = 0;
    int openTime = 0;
};

std::string stateName(BarrierState state);