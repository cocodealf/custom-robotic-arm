#include <Arduino.h>
#include <math.h>
#include <IntervalTimer.h>

#include "Motor.h"
#include "StepGenerator.h"

IntervalTimer stepTimer;

// calculate wanted speed of motor to steps pes second
void updateStepRate(Motor &motor) {
    motor.stepRate = motor.output / 360.0f * motor.stepsPerRevolution * motor.gearRatio;
}

// check every 10us if any motor should do step
void stepTimerISR() {
    for (int i = 0; i < MOTOR_COUNT; i++) {
        Motor &motor = motors[i];

        float rate = fabs(motor.stepRate);
        motor.stepAccumulator += rate * 0.00001f;

        if (motor.stepHigh) {
            digitalWriteFast(motor.stepPin, LOW);
            motor.stepHigh = false;
        }

        if (motor.stepAccumulator >= 1.0f) {
            motor.stepAccumulator -= 1.0f;
            digitalWriteFast(motor.stepPin, HIGH);
            motor.stepHigh = true;
        }
    }
}
