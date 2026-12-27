# Smart Parking Barrier Control System

## 1. Project Description

This project is a console-based parking barrier control system
developed in C++.

The main purpose of this project is to simulate an Electronic
Control Unit (ECU) that controls the entry and exit barriers
of a parking lot.

The system manages vehicle entry and exit, parking capacity,
barrier movements, sensors and emergency situations.

The project uses virtual time and simulated sensors.
No physical hardware is required.

## 2. System Features

- Maximum parking capacity of 50 vehicles
- Entry and exit barriers
- Vehicle detection
- Obstruction detection
- Automatic barrier opening and closing
- Motor feedback control
- Emergency stop
- Power failure simulation
- Watchdog mechanism
- Fault detection and recovery
- User input validation
- Virtual time management

## 3. System Specifications

| Specification | Value |
|---------------|-------|
| Parking capacity | 50 vehicles |
| Number of barriers | 2 |
| Opening time | 2000 ms |
| Closing time | 2000 ms |
| Open waiting time | 5000 ms |
| Sensor check interval | 10 ms |
| Main control interval | 100 ms |
| Watchdog timeout | 500 ms |

## 4. Programming Concepts

The following C++ concepts are used in this project.

- Classes
- Structures
- Enum classes
- Encapsulation
- Functions
- Conditional statements
- Loops
- References
- State machines
- Virtual time management
- Error handling
- Input validation

## 5. Project Structure

```text
ParkingControlSystem/
├── include/
│   ├── ParkingController.h
│   ├── Barrier.h
│   ├── Sensors.h
│   ├── SystemState.h
│   └── Watchdog.h
├── src/
│   ├── ParkingController.cpp
│   ├── Barrier.cpp
│   ├── Sensors.cpp
│   ├── Watchdog.cpp
│   └── main.cpp
├── tests/
│   └── test_scenarios.md
├── CMakeLists.txt
└── README.md
```

## 6. File Descriptions

| File | Description |
|------|-------------|
| ParkingController.h | Defines the main controller class. |
| Barrier.h | Defines the barrier structure. |
| Sensors.h | Defines the sensor structure. |
| SystemState.h | Defines system states and fault types. |
| Watchdog.h | Declares the watchdog function. |
| ParkingController.cpp | Controls parking operations and user commands. |
| Barrier.cpp | Controls barrier movements and safety checks. |
| Sensors.cpp | Simulates the position sensor. |
| Watchdog.cpp | Checks the watchdog timeout. |
| main.cpp | Starts the program and reads user commands. |
| test_scenarios.md | Contains the test scenarios. |
| CMakeLists.txt | Contains the build configuration. |
| README.md | Contains the project documentation. |

## 7. Data Structures

| Structure | Description |
|-----------|-------------|
| BarrierState | Stores the current barrier state. |
| ParkingState | Stores vehicle count and parking capacity. |
| SensorState | Stores sensor information. |
| MotorCommand | Stores the requested motor movement. |
| MotorFeedback | Stores the simulated motor movement. |
| FaultType | Defines different fault types. |
| SystemState | Stores the current system state. |
| Barrier | Stores barrier information. |
| ParkingController | Manages the complete system. |

## 8. Barrier States

The system uses five different barrier states.

| State | Description |
|-------|-------------|
| CLOSED | The barrier is completely closed. |
| OPENING | The barrier is moving up. |
| OPEN | The barrier is completely open. |
| CLOSING | The barrier is moving down. |
| STOPPED | The barrier movement is stopped. |

### Normal Barrier Operation

```text
CLOSED
   |
   v
OPENING
   |
   | 2000 ms
   v
OPEN
   |
   | 5000 ms
   v
CLOSING
   |
   | 2000 ms
   v
CLOSED
```

When an obstruction is detected during closing,
the barrier stops and opens again.

The barrier remains open while the obstruction is active.
After the obstruction is removed, the 5-second waiting
period starts again.

## 9. System States

The system has three main states.

| State | Description |
|-------|-------------|
| READY | The system is operating normally. |
| SAFETY_LOCK | The system is locked because of a fault. |
| RECOVERY | The system is waiting for safety checks and recovery. |

### System State Transitions

```text
READY
   |
   | FAULT
   v
SAFETY_LOCK
   |
   | CLEAR and RESET
   v
RECOVERY
   |
   | RESUME and safety checks
   v
READY
```

The system does not continue its previous movement
automatically after a RESET command.

## 10. Parking Capacity Management

The maximum parking capacity is 50 vehicles.

The following rules are applied.

- The number of vehicles cannot be negative.
- The number of vehicles cannot exceed 50.
- Entry is rejected when the parking lot is full.
- Exit is allowed when the parking lot is full.
- Exit is rejected when the parking lot is empty.
- Opening a barrier does not change the vehicle count.
- The vehicle count changes after a confirmed vehicle passage.
- Repeated detection of the same active sensor signal is rejected.

## 11. Sensors and Motor Control

The system uses simulated sensors.

| Sensor | Function |
|--------|----------|
| Vehicle Sensor | Detects vehicle passage. |
| Obstruction Sensor | Detects an obstacle under the barrier. |
| Position Sensor | Detects the barrier position. |
| Motor Feedback | Reports the simulated motor movement. |
| Emergency Stop | Stops the system in an emergency. |

### Motor Commands

- STOP
- UP
- DOWN

### Motor Feedback

- STILL
- MOVING_UP
- MOVING_DOWN

Motor commands and motor feedback are stored separately.

For example, the controller can send an UP command while
the motor remains still because of a motor fault.

The system detects this mismatch and enters SAFETY_LOCK.

## 12. Virtual Time Management

The project uses virtual time instead of real-time delays.

Each simulation step is 10 milliseconds.

The RUN command advances the virtual time.

For example:

```text
RUN 1000
```

This command advances the simulation by 1000 milliseconds.

The barrier height is represented by a value between
0 and 2000.

| Height | Barrier Position |
|--------|------------------|
| 0 | Completely closed |
| 500 | 25% open |
| 1000 | 50% open |
| 1500 | 75% open |
| 2000 | Completely open |

## 13. Watchdog Mechanism

The main control operation runs every 100 milliseconds.

The watchdog checks whether the main control operation
is running correctly.

If the main control operation does not update for
500 milliseconds, the system enters SAFETY_LOCK.

The watchdog continues running when the main control
operation is paused by the STALL command.

### Watchdog Boundary Values

| Time | Expected Behavior |
|------|-------------------|
| 490 ms | Normal operation |
| 499 ms | Normal operation |
| 500 ms | Watchdog timeout |
| 501 ms | Watchdog timeout |
| 510 ms | Watchdog timeout |

The watchdog condition is:

```cpp
milliseconds >= 500
```

At 499 ms, the condition is false.

At 500 ms, the condition becomes true.

At 501 ms, the condition is also true.

The simulation uses 10 ms time steps.
For this reason, 490 ms, 500 ms and 510 ms are used
for console testing.

## 14. Fault Management

The system supports five fault types.

| Fault Type | Description |
|------------|-------------|
| MOTOR | Motor failure |
| POSITION | Position sensor failure |
| ESTOP | Emergency stop |
| POWER | Power failure |
| WATCHDOG | Watchdog timeout |

When a fault occurs, both barriers stop and the system
enters SAFETY_LOCK.

New movement requests are rejected until the recovery
process is completed.

### Recovery Process

The recovery process has three main steps.

1. Clear the active fault.
2. Reset the system.
3. Check safety conditions and resume operation.

Example:

```text
FAULT MOTOR
CLEAR MOTOR
RESET
RESUME
```

The CLEAR command removes the fault source.

The RESET command changes the system state to RECOVERY.

The RESUME command checks the sensors and barrier positions
before returning to normal operation.

For a watchdog timeout, the system can be reset after
the main control pause ends.

## 15. User Commands

| Command | Description |
|---------|-------------|
| ENTRY | Requests vehicle entry. |
| EXIT | Requests vehicle exit. |
| PASS ENTRY | Simulates an entering vehicle. |
| PASS EXIT | Simulates an exiting vehicle. |
| OBSTRUCTION ON | Activates the obstruction sensor. |
| OBSTRUCTION OFF | Removes the obstruction. |
| RUN 1000 | Advances virtual time by 1000 ms. |
| STALL 500 | Pauses the main control for 500 ms. |
| FAULT MOTOR | Creates a motor fault. |
| FAULT POSITION | Creates a position sensor fault. |
| FAULT ESTOP | Activates the emergency stop. |
| FAULT POWER | Simulates a power failure. |
| CLEAR MOTOR | Clears the motor fault. |
| CLEAR POSITION | Clears the position sensor fault. |
| CLEAR ESTOP | Clears the emergency stop. |
| CLEAR POWER | Clears the power failure. |
| RESET | Resets the safety lock. |
| RESUME | Returns to normal operation after safety checks. |
| STATUS | Displays the current system information. |
| QUIT | Exits the program. |

## 16. Input Validation

The program checks user input before executing commands.

The following inputs are rejected.

- Unknown commands
- Missing parameters
- Extra parameters
- Incorrect parameters
- Negative time values
- Zero time values
- Non-numeric time values
- Time values that are not multiples of 10
- Time values greater than 3600000 milliseconds

The maximum time value for a single command is one hour.

Examples of invalid commands:

```text
ENTRY 123
STATUS ABC
RUN -100
RUN ABC
RUN 155
PASS MOTOR
QUIT 123
```

## 17. How to Compile and Run

### Requirements

- C++17 compatible compiler
- CMake 3.14 or higher for the CMake build
- A terminal or an IDE

### Compile With Clang

Open the terminal in the main project folder.

```bash
clang++ -std=c++17 -Iinclude src/*.cpp -o parking
```

Run the program.

```bash
./parking
```

### Compile With CMake

Create the build folder and configure the project.

```bash
cmake -S . -B build
```

Build the project.

```bash
cmake --build build
```

Run the program on macOS or Linux.

```bash
./build/ParkingControlSystem
```

## 18. Example Usage

### Vehicle Entry

```text
ENTRY
RUN 2000
PASS ENTRY
STATUS
```

Expected output:

```text
Vehicle entered.
Number of cars: 1

----- SYSTEM STATUS -----
Time: 2000 ms
Cars: 1
Capacity: 50
Available spaces: 49
System state: READY
Entry barrier: OPEN
Entry height: 2000
Exit barrier: CLOSED
Exit height: 0
Obstruction: OFF
Watchdog: 0 ms
-------------------------
```

### Vehicle Exit

```text
RUN 7000
EXIT
RUN 2000
PASS EXIT
STATUS
```

### Emergency Stop and Recovery

```text
FAULT ESTOP
STATUS
CLEAR ESTOP
RESET
RESUME
STATUS
```

## 19. Test Results

The following tests were performed using the console application.

| No | Test Scenario | Expected Result | Actual Result | Status |
|----|---------------|-----------------|---------------|--------|
| 1 | Entry when full | Entry is rejected. | Entry was rejected at 50 cars. | PASS |
| 2 | Exit when full | Exit is allowed. | The vehicle count decreased to 49. | PASS |
| 3 | Exit when empty | Vehicle count stays at zero. | The vehicle count remained at zero. | PASS |
| 4 | Obstruction during closing | The barrier stops and reopens. | The barrier started opening again. | PASS |
| 5 | Obstruction for 10 seconds | The waiting timer restarts after removal. | Closing started 5 seconds after removal. | PASS |
| 6 | Emergency stop during movement | Both barriers stop. | Both barriers stopped. | PASS |
| 7 | Reset with an active fault | Reset is rejected. | The system stayed in SAFETY_LOCK. | PASS |
| 8 | Reset without resume | The barrier remains stopped. | The system stayed in RECOVERY. | PASS |
| 9 | Resume under unsafe conditions | Resume is rejected. | The system rejected the RESUME command. | PASS |
| 10 | Watchdog timeout | The system locks at 500 ms. | The system locked at 500 ms. | PASS |
| 11 | Motor feedback mismatch | A motor fault is detected. | The mismatch was detected. | PASS |
| 12 | Repeated vehicle detection | The vehicle is counted once. | The vehicle count remained at 1. | PASS |
| 13 | Invalid time values | Invalid values are rejected. | All invalid values were rejected. | PASS |
| 14 | Invalid command parameters | Invalid commands are rejected. | Invalid commands were rejected. | PASS |
| 15 | Power failure during movement | The barrier stops immediately. | The barrier stopped at height 1500. | PASS |

### Test Summary

| Description | Result |
|-------------|--------|
| Total tests | 15 |
| Passed tests | 15 |
| Failed tests | 0 |
| Success rate | 100% |

Detailed test steps are available in
[tests/test_scenarios.md](tests/test_scenarios.md).

## 20. Simulation Limitations

- The system does not use physical hardware.
- The program uses virtual time with 10 ms steps.
- The obstruction command controls both barriers.
- A vehicle passage signal remains active until the next
  simulation step.
- A partially open barrier moves upward after successful recovery.

## 21. Conclusion

In this project, a smart parking barrier control system was
developed using C++.

The system controls vehicle entry and exit, parking capacity,
barrier movements and emergency situations.

The project demonstrates the use of classes, structures,
state machines, sensors, virtual time and fault management.

All 15 required test scenarios were completed successfully.