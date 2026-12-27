#include "ParkingController.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

void ParkingController::request(Barrier& gate, bool entering)
{
    if (system != SystemState::READY)
    {
        cout << "System is not ready." << endl;
        return;
    }

    if (gate.state != BarrierState::CLOSED)
    {
        cout << "Barrier is not closed." << endl;
        return;
    }

    if (entering == true && parking.cars >= parking.capacity)
    {
        cout << "Parking is full." << endl;
        return;
    }

    if (entering == false && parking.cars == 0)
    {
        cout << "Parking is empty." << endl;
        return;
    }

    openGate(gate);
}

void ParkingController::pass(Barrier& gate, bool entering)
{
    if (system != SystemState::READY)
    {
        cout << "System is not ready." << endl;
        return;
    }

    if (gate.state != BarrierState::OPEN)
    {
        cout << "Barrier is not open." << endl;
        return;
    }

    if (gate.sensor.vehicle == true)
    {
        cout << "Vehicle already detected." << endl;
        return;
    }

    if (entering == true)
    {
        if (parking.cars < parking.capacity)
        {
            parking.cars++;
            cout << "Vehicle entered." << endl;
        }
        else
        {
            cout << "Parking is full." << endl;
            return;
        }
    }
    else
    {
        if (parking.cars > 0)
        {
            parking.cars--;
            cout << "Vehicle exited." << endl;
        }
        else
        {
            cout << "Parking is empty." << endl;
            return;
        }
    }

    gate.sensor.vehicle = true;

    cout << "Number of cars: " << parking.cars << endl;
}

void ParkingController::run(int duration, bool stalled)
{
    for (int i = 0; i < duration; i = i + 10)
    {
        time = time + 10;

        entry.sensor.vehicle = false;
        exitGate.sensor.vehicle = false;

        if (system == SystemState::READY)
        {
            tick(entry);
            tick(exitGate);

            watchdog = watchdog + 10;

            if (expired(watchdog) == true)
            {
                lockSystem(FaultType::WATCHDOG);
            }
            else if (stalled == false && time % 100 == 0)
            {
                watchdog = 0;

                closeGate(entry);
                closeGate(exitGate);
            }
        }
    }
}

void ParkingController::lockSystem(FaultType fault)
{
    system = SystemState::SAFETY_LOCK;

    stop(entry);
    stop(exitGate);

    if (fault == FaultType::MOTOR)
    {
        cout << "Motor fault." << endl;
    }
    else if (fault == FaultType::POSITION)
    {
        cout << "Position sensor fault." << endl;
    }
    else if (fault == FaultType::ESTOP)
    {
        cout << "Emergency stop activated." << endl;
    }
    else if (fault == FaultType::POWER)
    {
        cout << "Power failure." << endl;
    }
    else if (fault == FaultType::WATCHDOG)
    {
        cout << "Watchdog timeout." << endl;
    }

    cout << "System is locked." << endl;
}

void ParkingController::setFault(string name, bool active)
{
    FaultType fault = FaultType::NONE;

    if (name == "MOTOR")
    {
        motorBroken = active;
        fault = FaultType::MOTOR;
    }
    else if (name == "POSITION")
    {
        positionBroken = active;
        fault = FaultType::POSITION;
    }
    else if (name == "ESTOP")
    {
        entry.sensor.emergencyStop = active;
        exitGate.sensor.emergencyStop = active;

        fault = FaultType::ESTOP;
    }
    else if (name == "POWER")
    {
        powerOff = active;
        fault = FaultType::POWER;
    }
    else
    {
        cout << "Invalid fault type." << endl;
        return;
    }

    updateMotorAndSensors(entry);
    updateMotorAndSensors(exitGate);

    if (active == true)
    {
        if (fault == FaultType::MOTOR &&
            (entry.command != MotorCommand::STOP ||
             exitGate.command != MotorCommand::STOP))
        {
            cout << "Motor feedback mismatch." << endl;

            checkMotor(entry);
            checkMotor(exitGate);
        }
        else
        {
            lockSystem(fault);
        }
    }
    else
    {
        cout << "Fault cleared." << endl;
    }
}

void ParkingController::recover(string action)
{
    if (motorBroken == true ||
        positionBroken == true ||
        powerOff == true ||
        entry.sensor.emergencyStop == true ||
        exitGate.sensor.emergencyStop == true)
    {
        cout << "Fault is still active." << endl;
        return;
    }

    if (action == "RESET")
    {
        if (system == SystemState::SAFETY_LOCK)
        {
            system = SystemState::RECOVERY;
            watchdog = 0;

            cout << "System reset completed." << endl;
        }
        else
        {
            cout << "Reset is not allowed." << endl;
        }
    }
    else if (action == "RESUME")
    {
        if (system != SystemState::RECOVERY)
        {
            cout << "Resume is not allowed." << endl;
            return;
        }

        if (safe(entry) == true && safe(exitGate) == true)
        {
            system = SystemState::READY;

            restore(entry);
            restore(exitGate);

            cout << "System resumed." << endl;
        }
        else
        {
            cout << "Safety conditions are not met." << endl;
        }
    }
    else
    {
        cout << "Invalid recovery command." << endl;
    }
}

void ParkingController::status()
{
    cout << "----- SYSTEM STATUS -----" << endl;

    cout << "Time: " << time << " ms" << endl;

    cout << "Cars: " << parking.cars << endl;
    cout << "Capacity: " << parking.capacity << endl;
    cout << "Available spaces: "
         << parking.capacity - parking.cars << endl;

    cout << "System state: ";

    if (system == SystemState::READY)
    {
        cout << "READY" << endl;
    }
    else if (system == SystemState::SAFETY_LOCK)
    {
        cout << "SAFETY_LOCK" << endl;
    }
    else if (system == SystemState::RECOVERY)
    {
        cout << "RECOVERY" << endl;
    }

    cout << "Entry barrier: " << stateName(entry.state) << endl;
    cout << "Entry height: " << entry.height << endl;

    cout << "Exit barrier: " << stateName(exitGate.state) << endl;
    cout << "Exit height: " << exitGate.height << endl;

    cout << "Obstruction: ";

    if (entry.sensor.obstruction == true)
    {
        cout << "ON" << endl;
    }
    else
    {
        cout << "OFF" << endl;
    }

    cout << "Watchdog: " << watchdog << " ms" << endl;

    cout << "-------------------------" << endl;
}

bool ParkingController::execute(string line)
{
    stringstream input(line);

    string command;
    string parameter;
    string extra;

    input >> command >> parameter >> extra;

    if (extra != "")
    {
        cout << "Invalid command." << endl;
        return true;
    }

    if (command == "QUIT" && parameter == "")
    {
        return false;
    }
    else if (command == "ENTRY" && parameter == "")
    {
        request(entry, true);
    }
    else if (command == "EXIT" && parameter == "")
    {
        request(exitGate, false);
    }
    else if (command == "PASS" && parameter == "ENTRY")
    {
        pass(entry, true);
    }
    else if (command == "PASS" && parameter == "EXIT")
    {
        pass(exitGate, false);
    }
    else if (command == "OBSTRUCTION" && parameter == "ON")
    {
        entry.sensor.obstruction = true;
        exitGate.sensor.obstruction = true;

        protect(entry);
        protect(exitGate);

        cout << "Obstruction detected." << endl;
    }
    else if (command == "OBSTRUCTION" && parameter == "OFF")
    {
        entry.sensor.obstruction = false;
        exitGate.sensor.obstruction = false;

        cout << "Obstruction removed." << endl;
    }
    else if (command == "RUN" || command == "STALL")
    {
        int duration = 0;

        if (parameter == "")
        {
            cout << "Missing time value." << endl;
            return true;
        }

        for (int i = 0; i < parameter.length(); i++)
        {
            if (parameter[i] < '0' || parameter[i] > '9')
            {
                cout << "Invalid time value." << endl;
                return true;
            }
        }

        stringstream number(parameter);

        if (!(number >> duration))
        {
            cout << "Invalid time value." << endl;
            return true;
        }

        if (duration <= 0 || duration > 3600000)
        {
            cout << "Invalid time value." << endl;
            return true;
        }

        if (duration % 10 != 0)
        {
            cout << "Time must be a multiple of 10." << endl;
            return true;
        }

        if (command == "RUN")
        {
            run(duration, false);
        }
        else
        {
            run(duration, true);
        }
    }
    else if (command == "FAULT" && parameter != "")
    {
        setFault(parameter, true);
    }
    else if (command == "CLEAR" && parameter != "")
    {
        setFault(parameter, false);
    }
    else if (command == "RESET" && parameter == "")
    {
        recover("RESET");
    }
    else if (command == "RESUME" && parameter == "")
    {
        recover("RESUME");
    }
    else if (command == "STATUS" && parameter == "")
    {
        status();
    }
    else
    {
        cout << "Invalid command." << endl;
    }

    return true;
}