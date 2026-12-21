#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>

constexpr int MOTOR_COUNT = 6;

struct Motor {
    // Hardware
    uint8_t stepPin;
    uint8_t dirPin;
    uint8_t enablePin;
    uint32_t stepsPerRevolution;
    float gearRatio;
    bool inverted;

    // Limity
    float maxSpeed;
    float maxAcceleration;

    // Stav
    float encoderAngle;
    float position;
    float velocity;

    // PID
    float kp;
    float ki;
    float kd;
    float integral;
    float output;
    float positionErrorMax;

    // Trajectory
    float targetPosition;
    float trajectoryStartPosition;
    float referencePosition;
    float referenceVelocity;
    float trajectoryTime;
    uint32_t trajectoryStartTime;

    // Step generator
    float stepRate;
    float stepAccumulator;
    bool stepHigh;
};

extern Motor motors[MOTOR_COUNT];
extern float targetPositions[MOTOR_COUNT];

#endif
