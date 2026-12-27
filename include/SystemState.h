#pragma once

enum class BarrierState
{
    CLOSED,
    OPENING,
    OPEN,
    CLOSING,
    STOPPED
};

enum class SystemState
{
    READY,
    SAFETY_LOCK,
    RECOVERY
};

enum class MotorCommand
{
    STOP,
    UP,
    DOWN
};

enum class MotorFeedback
{
    STILL,
    MOVING_UP,
    MOVING_DOWN
};

enum class FaultType
{
    NONE,
    MOTOR,
    POSITION,
    ESTOP,
    POWER,
    WATCHDOG
};

struct ParkingState
{
    int cars = 0;
    int capacity = 50;
};