#include <Arduino.h>

#include "Motor.h"
#include "PID.h"

// PID, during movement to new target position will be active only P regulator, I and D regulators will be active only to stay in position
void updatePID(Motor &motor, float dt) {
    float positionError = motor.referencePosition - motor.position;
    float velocityError = motor.referenceVelocity - motor.velocity;

    float P = motor.kp * positionError;
    float D = motor.kd * velocityError;
    float I = motor.integral + motor.ki * positionError * dt;

    if (motor.referenceVelocity + P + I + D >= -motor.maxSpeed &&
        motor.referenceVelocity + P + I + D <= motor.maxSpeed) {
        motor.integral = I;
    }

    if (motor.referenceVelocity == 0 &&
        motor.targetPosition - motor.position <= 0.05 &&
        motor.targetPosition - motor.position >= -0.05) {
        motor.output = 0;
    } else {
        motor.output = motor.referenceVelocity + P + motor.integral + D;
    }

    motor.output = constrain(motor.output, -motor.maxSpeed, motor.maxSpeed);

    if (motor.output >= 0 && !motor.inverted) digitalWriteFast(motor.dirPin, HIGH);
    else if (motor.output >= 0 && motor.inverted) digitalWriteFast(motor.dirPin, LOW);
    else if (!motor.inverted) digitalWriteFast(motor.dirPin, LOW);
    else digitalWriteFast(motor.dirPin, HIGH);

    if (motor.targetPosition >= motor.trajectoryStartPosition &&
        motor.position - motor.targetPosition > motor.positionErrorMax) {
        motor.positionErrorMax = motor.position - motor.targetPosition;
    }

    if (motor.targetPosition < motor.trajectoryStartPosition &&
        motor.targetPosition - motor.position > motor.positionErrorMax) {
        motor.positionErrorMax = motor.targetPosition - motor.position;
    }
}
