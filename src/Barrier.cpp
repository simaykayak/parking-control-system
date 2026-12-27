#include "ParkingController.h"
#include <iostream>
#include <string>

using namespace std;

string stateName(BarrierState state)
{
    if (state == BarrierState::CLOSED)
    {
        return "CLOSED";
    }
    else if (state == BarrierState::OPENING)
    {
        return "OPENING";
    }
    else if (state == BarrierState::OPEN)
    {
        return "OPEN";
    }
    else if (state == BarrierState::CLOSING)
    {
        return "CLOSING";
    }
    else if (state == BarrierState::STOPPED)
    {
        return "STOPPED";
    }
    else
    {
        return "UNKNOWN";
    }
}

void ParkingController::updateMotorAndSensors(Barrier& gate)
{
    readSensors(gate.sensor, gate.height, positionBroken);

    gate.feedback = MotorFeedback::STILL;

    if (motorBroken == true || powerOff == true)
    {
        return;
    }

    if (gate.command == MotorCommand::UP && gate.height < 2000)
    {
        gate.feedback = MotorFeedback::MOVING_UP;
    }
    else if (gate.command == MotorCommand::DOWN && gate.height > 0)
    {
        gate.feedback = MotorFeedback::MOVING_DOWN;
    }
}

void ParkingController::stop(Barrier& gate)
{
    gate.command = MotorCommand::STOP;
    gate.state = BarrierState::STOPPED;
    gate.openTime = 0;

    updateMotorAndSensors(gate);
}

void ParkingController::checkMotor(Barrier& gate)
{
    updateMotorAndSensors(gate);

    if (gate.command == MotorCommand::UP)
    {
        if (gate.feedback != MotorFeedback::MOVING_UP)
        {
            lockSystem(FaultType::MOTOR);
        }
    }
    else if (gate.command == MotorCommand::DOWN)
    {
        if (gate.feedback != MotorFeedback::MOVING_DOWN)
        {
            lockSystem(FaultType::MOTOR);
        }
    }
}

void ParkingController::openGate(Barrier& gate)
{
    if (system != SystemState::READY)
    {
        return;
    }

    if (gate.state == BarrierState::CLOSED ||
        gate.state == BarrierState::CLOSING ||
        gate.state == BarrierState::STOPPED)
    {
        gate.state = BarrierState::OPENING;
        gate.command = MotorCommand::UP;
        gate.openTime = 0;

        checkMotor(gate);
    }
}

void ParkingController::closeGate(Barrier& gate)
{
    updateMotorAndSensors(gate);

    if (system != SystemState::READY)
    {
        return;
    }

    if (gate.state != BarrierState::OPEN)
    {
        return;
    }

    if (gate.sensor.obstruction == true)
    {
        return;
    }

    if (gate.sensor.vehicle == true)
    {
        return;
    }

    if (gate.openTime < 5000)
    {
        return;
    }

    if (gate.feedback != MotorFeedback::STILL)
    {
        return;
    }

    if (gate.sensor.position != 2000)
    {
        return;
    }

    gate.state = BarrierState::CLOSING;
    gate.command = MotorCommand::DOWN;

    checkMotor(gate);
}

void ParkingController::protect(Barrier& gate)
{
    if (gate.sensor.obstruction == true ||
        gate.sensor.vehicle == true)
    {
        gate.openTime = 0;

        if (gate.state == BarrierState::CLOSING)
        {
            stop(gate);

            if (gate.height == 2000)
            {
                gate.state = BarrierState::OPEN;
            }
            else
            {
                openGate(gate);
            }
        }
    }
}

void ParkingController::tick(Barrier& gate)
{
    if (system != SystemState::READY)
    {
        return;
    }

    protect(gate);

    if (gate.feedback == MotorFeedback::MOVING_UP)
    {
        gate.height = gate.height + 10;
    }
    else if (gate.feedback == MotorFeedback::MOVING_DOWN)
    {
        gate.height = gate.height - 10;
    }

    updateMotorAndSensors(gate);

    if (gate.state == BarrierState::OPEN)
    {
        if (gate.sensor.obstruction == false &&
            gate.sensor.vehicle == false)
        {
            gate.openTime = gate.openTime + 10;
        }
    }
    else if (gate.state == BarrierState::OPENING)
    {
        if (gate.sensor.position == 2000)
        {
            stop(gate);
            gate.state = BarrierState::OPEN;
        }
    }
    else if (gate.state == BarrierState::CLOSING)
    {
        if (gate.sensor.position == 0)
        {
            stop(gate);
            gate.state = BarrierState::CLOSED;
        }
    }
}

bool ParkingController::safe(Barrier& gate)
{
    updateMotorAndSensors(gate);

    if (gate.sensor.obstruction == true)
    {
        return false;
    }

    if (gate.sensor.vehicle == true)
    {
        return false;
    }

    if (gate.sensor.emergencyStop == true)
    {
        return false;
    }

    if (gate.sensor.position != gate.height)
    {
        return false;
    }

    if (gate.height < 0 || gate.height > 2000)
    {
        return false;
    }

    if (gate.feedback != MotorFeedback::STILL)
    {
        return false;
    }

    if (gate.command != MotorCommand::STOP)
    {
        return false;
    }

    return true;
}

void ParkingController::restore(Barrier& gate)
{
    if (gate.height == 0)
    {
        gate.state = BarrierState::CLOSED;
    }
    else if (gate.height == 2000)
    {
        gate.state = BarrierState::OPEN;
    }
    else
    {
        openGate(gate);
    }
}