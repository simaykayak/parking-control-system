#pragma once

#include "Barrier.h"
#include "Watchdog.h"
#include <string>

class ParkingController
{
private:

    ParkingState parking;

    Barrier entry;
    Barrier exitGate;

    SystemState system = SystemState::READY;

    bool motorBroken = false;
    bool positionBroken = false;
    bool powerOff = false;

    int watchdog = 0;
    long long time = 0;

    // Motor functions
    void updateMotorAndSensors(Barrier& gate);
    void checkMotor(Barrier& gate);
    void stop(Barrier& gate);

    // Barrier functions
    void openGate(Barrier& gate);
    void closeGate(Barrier& gate);
    void protect(Barrier& gate);

    // Parking functions
    void request(Barrier& gate, bool entering);
    void pass(Barrier& gate, bool entering);

    // Time functions
    void tick(Barrier& gate);
    void run(int duration, bool stalled);

    // Safety functions
    void lockSystem(FaultType fault);
    bool safe(Barrier& gate);
    void restore(Barrier& gate);
    void recover(std::string action);
    void setFault(std::string name, bool active);

    // Status function
    void status();

public:

    bool execute(std::string line);
};