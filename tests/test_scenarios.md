# Smart Parking Control System - Test Scenarios

## Introduction

This document includes 15 test scenarios for the Smart Parking
Control System.

The purpose of these tests is to check the parking capacity,
barrier movements, sensors, safety conditions and error handling.

Start the program with an empty parking lot before each test
unless another starting condition is given.

---

## Test 1 - Entry When Parking Is Full

**Purpose**

Check that a vehicle cannot enter when the parking lot is full.

**Steps**

- Fill the parking lot with 50 vehicles.
- Send an entry request.
- Check the system status.

**Commands**

Repeat the following commands 50 times.

```
ENTRY
RUN 2000
PASS ENTRY
RUN 7000
```

Then enter the following commands.

```
ENTRY
STATUS
```

**Expected Result**

- The entry barrier stays closed.
- The number of cars stays at 50.
- The system displays "Parking is full."

**Actual Result**

The entry request was rejected and the number of cars stayed at 50.

**Test Result:** PASS

---

## Test 2 - Exit When Parking Is Full

**Purpose**

Check that a vehicle can exit when the parking lot is full.

**Starting Condition**

The parking lot contains 50 vehicles after Test 1.

**Commands**

```
EXIT
RUN 2000
STATUS
PASS EXIT
STATUS
```

**Expected Result**

- The exit barrier opens.
- The number of cars decreases to 49 after the vehicle passes.
- One parking space becomes available.

**Actual Result**

The exit barrier opened and the number of cars decreased to 49.

**Test Result:** PASS

---

## Test 3 - Exit When Parking Is Empty

**Purpose**

Check that the number of cars cannot become negative.

**Commands**

```
EXIT
PASS EXIT
STATUS
```

**Expected Result**

- The exit barrier stays closed.
- The number of cars stays at 0.
- The system displays "Parking is empty."

**Actual Result**

The exit request was rejected and the number of cars stayed at 0.

**Test Result:** PASS

---

## Test 4 - Obstruction During Closing

**Purpose**

Check that the barrier opens again when an obstruction is detected
during closing.

**Commands**

```
ENTRY
RUN 8000
STATUS
OBSTRUCTION ON
STATUS
```

**Expected Result**

- The barrier stops closing.
- The barrier starts opening again.
- The obstruction sensor becomes active.

**Actual Result**

The barrier stopped closing and started opening again.

**Test Result:** PASS

---

## Test 5 - Obstruction for 10 Seconds

**Purpose**

Check that the barrier stays open while an obstruction is present.

**Starting Condition**

The obstruction is active after Test 4.

**Commands**

```
RUN 10000
STATUS
OBSTRUCTION OFF
RUN 4900
STATUS
RUN 100
STATUS
```

**Expected Result**

- The barrier stays open while the obstruction is active.
- The open timer restarts after the obstruction is removed.
- The barrier starts closing after 5 seconds.

**Actual Result**

The barrier stayed open for 10 seconds and started closing
5 seconds after the obstruction was removed.

**Test Result:** PASS

---

## Test 6 - Emergency Stop During Movement

**Purpose**

Check that the barrier stops when the emergency stop is activated.

**Commands**

```
ENTRY
RUN 1000
FAULT ESTOP
STATUS
RUN 2000
STATUS
```

**Expected Result**

- The barrier stops immediately.
- The system enters SAFETY_LOCK.
- The barrier height does not change.

**Actual Result**

The barrier stopped at height 1000 and the system entered
SAFETY_LOCK.

**Test Result:** PASS

---

## Test 7 - Reset With an Active Fault

**Purpose**

Check that the system cannot reset while a fault is active.

**Commands**

```
FAULT ESTOP
RESET
STATUS
```

**Expected Result**

- The reset command is rejected.
- The system stays in SAFETY_LOCK.
- The system displays "Fault is still active."

**Actual Result**

The reset command was rejected and the system stayed locked.

**Test Result:** PASS

---

## Test 8 - Reset Without Resume

**Purpose**

Check that the barrier does not move automatically after a reset.

**Commands**

```
ENTRY
RUN 1000
FAULT ESTOP
CLEAR ESTOP
RESET
RUN 1000
STATUS
```

**Expected Result**

- The system enters RECOVERY.
- The barrier remains stopped.
- The barrier height stays at 1000.

**Actual Result**

The system entered RECOVERY and the barrier did not move.

**Test Result:** PASS

---

## Test 9 - Resume Under Unsafe Conditions

**Purpose**

Check that the system cannot resume when an obstruction is present.

**Commands**

```
ENTRY
RUN 1000
FAULT ESTOP
CLEAR ESTOP
RESET
OBSTRUCTION ON
RESUME
STATUS
OBSTRUCTION OFF
RESUME
STATUS
```

**Expected Result**

- The first RESUME command is rejected.
- The system stays in RECOVERY.
- The system returns to READY after the obstruction is removed
  and RESUME is entered again.

**Actual Result**

The system rejected the first RESUME command and resumed
after the obstruction was removed.

**Test Result:** PASS

---

## Test 10 - Watchdog Timeout

**Purpose**

Check the watchdog timeout at the 500 ms limit.

**Commands**

```
STALL 490
STATUS
STALL 10
STATUS
STALL 10
STATUS
```

**Expected Result**

- At 490 ms, the system is READY.
- At 500 ms, the watchdog timeout occurs.
- At 510 ms, the system remains in SAFETY_LOCK.

**Actual Result**

The watchdog timeout occurred at exactly 500 ms.
The system entered SAFETY_LOCK and stopped both barriers.

**Boundary Values**

| Time | Expected Behavior |
|------|-------------------|
| 490 ms | Normal operation |
| 499 ms | Normal operation |
| 500 ms | Watchdog timeout |
| 501 ms | Watchdog timeout |
| 510 ms | Watchdog timeout |

The simulation uses 10 ms time steps.
The 499 ms and 501 ms values are logical boundary cases.
The console tests use 490 ms, 500 ms and 510 ms.

**Test Result:** PASS

---

## Test 11 - Motor Feedback Mismatch

**Purpose**

Check that the system detects a motor failure during movement.

**Commands**

```
ENTRY
RUN 1000
FAULT MOTOR
STATUS
```

**Expected Result**

- The motor command and motor feedback do not match.
- The system detects the motor fault.
- Both barriers stop.
- The system enters SAFETY_LOCK.

**Actual Result**

The system detected the motor feedback mismatch and stopped
both barriers.

**Test Result:** PASS

---

## Test 12 - Repeated Vehicle Detection

**Purpose**

Check that the same vehicle is not counted more than once
while the vehicle sensor is active.

**Commands**

```
ENTRY
RUN 2000
PASS ENTRY
PASS ENTRY
STATUS
```

**Expected Result**

- The first vehicle passage is accepted.
- The second passage is rejected.
- The number of cars is 1.

**Actual Result**

The vehicle was counted only once.
The system displayed "Vehicle already detected."

**Test Result:** PASS

---

## Test 13 - Invalid Time Values

**Purpose**

Check that the system rejects invalid time values.

**Commands**

```
RUN -1000
RUN 999999999999999999999
RUN 0
RUN 155
RUN ABC
STATUS
```

**Expected Result**

- Negative values are rejected.
- Very large values are rejected.
- Zero is rejected.
- Values that are not multiples of 10 are rejected.
- Non-numeric values are rejected.
- The simulation time does not change.

**Actual Result**

All invalid time values were rejected.
The simulation time did not change.

**Test Result:** PASS

---

## Test 14 - Invalid Command Parameters

**Purpose**

Check that the system rejects missing, incorrect and extra
parameters.

**Commands**

```
ENTRY 123
EXIT ABC
STATUS 100
RESET MOTOR
RESUME NOW
QUIT 123
RUN
PASS
FAULT
RUN 1000 ABC
PASS ENTRY EXIT
```

**Expected Result**

- Invalid commands are rejected.
- The system state does not change.
- The program does not exit when QUIT has an extra parameter.

**Actual Result**

All invalid commands were rejected and the program continued
running.

**Test Result:** PASS

---

## Test 15 - Power Failure During Movement

**Purpose**

Check that the barrier stops during a power failure.

**Commands**

```
ENTRY
RUN 1500
FAULT POWER
STATUS
RUN 2000
STATUS
CLEAR POWER
RESET
RESUME
RUN 500
STATUS
```

**Expected Result**

- The barrier stops during the power failure.
- The system enters SAFETY_LOCK.
- The barrier height does not change during the failure.
- The barrier opens completely after recovery.

**Actual Result**

The barrier stopped at height 1500.
After the power fault was cleared, the system was reset and
resumed successfully.

**Test Result:** PASS

---

## Test Summary

| Test No | Test Name | Result |
|---------|-----------|--------|
| 1 | Entry When Parking Is Full | PASS |
| 2 | Exit When Parking Is Full | PASS |
| 3 | Exit When Parking Is Empty | PASS |
| 4 | Obstruction During Closing | PASS |
| 5 | Obstruction for 10 Seconds | PASS |
| 6 | Emergency Stop During Movement | PASS |
| 7 | Reset With an Active Fault | PASS |
| 8 | Reset Without Resume | PASS |
| 9 | Resume Under Unsafe Conditions | PASS |
| 10 | Watchdog Timeout | PASS |
| 11 | Motor Feedback Mismatch | PASS |
| 12 | Repeated Vehicle Detection | PASS |
| 13 | Invalid Time Values | PASS |
| 14 | Invalid Command Parameters | PASS |
| 15 | Power Failure During Movement | PASS |

## Final Results

- Total Tests: 15
- Passed Tests: 15
- Failed Tests: 0