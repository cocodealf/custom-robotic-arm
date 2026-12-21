#include <Arduino.h>
#include <Wire.h>

#include "Motor.h"
#include "Encoder.h"
#include "Trajectory.h"
#include "PID.h"
#include "StepGenerator.h"
#include "Uart.h"
#include "Commands.h"

uint32_t lastControlTime = 0;
uint8_t encoderRequest = 0b00000000;
uint8_t encoderRequestAll = 0b00111111;
uint32_t now = 0;
uint32_t controlTime = 0;

void setup() {
    Wire.begin();
    Wire.setClock(100000);
    Serial.begin(115200);

    for (int i = 0; i < MOTOR_COUNT; i++) {
        pinMode(motors[i].stepPin, OUTPUT);
        pinMode(motors[i].dirPin, OUTPUT);
        pinMode(motors[i].enablePin, OUTPUT);

        digitalWriteFast(motors[i].stepPin, LOW);
        digitalWriteFast(motors[i].dirPin, LOW);

        // ENABLE is active in LOW
        digitalWriteFast(motors[i].enablePin, LOW);
    }

    //initializeEncoders();
    newTrajectory();
    while(!inicializeUART(1000)){

    }

    lastControlTime = micros();
    stepTimer.begin(stepTimerISR, 10);
}

void loop() {
    now = micros();

    if (now - lastControlTime >= 1400) {
        float dt = (now - lastControlTime) * 1e-6f;
        //lastControlTime = now;

        //getPosition(dt);
        uint32_t startTime = micros();

        requestUART(encoderRequestAll);

        while (!incomingUART(dt)) {

            if (micros() - startTime > 1000) {
                Serial.println("UART timeout!");
                break;
            }
        }

        for(int i = 0; i < MOTOR_COUNT; i++){
            Serial.println(motors[i]. position);
        }

        for (int i = 0; i < MOTOR_COUNT; i++) {
            updateTrajectory(motors[i]);
            updatePID(motors[i], dt, i);
            updateStepRate(motors[i]);
        }

        controlTime = micros() - lastControlTime;
        Serial.println("control time: " + String(controlTime));
        lastControlTime = now;
    }

    if (Serial.available()) {
        commands();
    }
}
