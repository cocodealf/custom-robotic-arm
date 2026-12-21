#include <Arduino.h>
#include <math.h>

#include "Motor.h"
#include "Trajectory.h"

// calculate the time of a motor to move into target position
float calculateTrajectoryTime(Motor &motor, float targetPosition) {
    Serial.println("calculateTrajectoryTime");

    float dq = fabs(targetPosition - motor.position);
    float timeVelocity = 1.875f * dq / motor.maxSpeed;
    float timeAcceleration = sqrt(5.7735f * dq / motor.maxAcceleration);

    return max(timeVelocity, timeAcceleration);
}

// set parametres of trajectory of all motors with synchronized time
void newTrajectory() {
    Serial.println("newTrajectory");
    float syncTime = 0.0f;

    // find the longet time of trajectory
    for (int i = 0; i < MOTOR_COUNT; i++) {
        float time = calculateTrajectoryTime(motors[i], targetPositions[i]);
        Serial.print("trajectory time: ");
        Serial.println(time);

        if (time > syncTime) {
            syncTime = time;
        }
    }

    uint32_t startTime = micros();

    for (int i = 0; i < MOTOR_COUNT; i++) {
        motors[i].targetPosition = targetPositions[i];
        motors[i].trajectoryStartPosition = motors[i].position;
        motors[i].trajectoryTime = syncTime;
        motors[i].trajectoryStartTime = startTime;
        motors[i].referencePosition = motors[i].position;
        motors[i].referenceVelocity = 0;
        motors[i].integral = 0;
        motors[i].positionErrorMax = 0;
    }
}

// Quintic polynomial – calculate reference position and speed
void updateTrajectory(Motor &motor) {
    uint32_t elapsed_us = micros() - motor.trajectoryStartTime;
    float t = elapsed_us * 1e-6f;
    float T = motor.trajectoryTime;

    if (t >= T) {
        motor.referencePosition = motor.targetPosition;
        motor.referenceVelocity = 0;
        return;
    }

    if (T <= 0.0f) {
        motor.referencePosition = motor.targetPosition;
        motor.referenceVelocity = 0.0f;
        return;
    }

    float s = t / T;
    float dq = motor.targetPosition - motor.trajectoryStartPosition;

    motor.referencePosition = motor.trajectoryStartPosition + dq *
        (10.0f * s * s * s - 15.0f * s * s * s * s + 6.0f * s * s * s * s * s);

    motor.referenceVelocity = (dq / T) *
        (30.0f * s * s - 60.0f * s * s * s + 30.0f * s * s * s * s);
}
