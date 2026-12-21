#include <Arduino.h>
#include <stdlib.h>
#include "Motor.h"
#include "Trajectory.h"
#include "Uart.h"

#define INITIALIZE_UART 0b10000000
#define REQUEST_ENCODERS 0b00000001
#define READ_SET_PERIOD 0b00000010
#define REQUEST_DEBUG 0b00000100

void commands(){
    // Příkazy pro ovládání ramene.
    if (Serial.available()) {
        String command = Serial.readStringUntil('\n');
        command.trim();

        int motor;
        float value;

        // Target position – set targeted position of motor
        if (sscanf(command.c_str(), "tp %d %f", &motor, &value) == 2) {
            if (motor >= 0 && motor < MOTOR_COUNT) {
                targetPositions[motor] = value;

                Serial.print("Motor ");
                Serial.print(motor);
                Serial.print(" target position = ");
                Serial.println(value);

                newTrajectory();
            } else {
                Serial.println("Invalid motor number");
            }
        }

        // set proportional konstant
        else if (sscanf(command.c_str(), "kp %d %f", &motor, &value) == 2) {
            if (motor >= 0 && motor < MOTOR_COUNT) {
                motors[motor].kp = value;
                Serial.print("Motor ");
                Serial.print(motor);
                Serial.print(" Kp = ");
                Serial.println(value);
            } else {
                Serial.println("Invalid motor number");
            }
        }

        // set integation konstant
        else if (sscanf(command.c_str(), "ki %d %f", &motor, &value) == 2) {
            if (motor >= 0 && motor < MOTOR_COUNT) {
                motors[motor].ki = value;
                Serial.print("Motor ");
                Serial.print(motor);
                Serial.print(" Ki = ");
                Serial.println(value);
            } else {
                Serial.println("Invalid motor number");
            }
        }

        // set derivation konstant
        else if (sscanf(command.c_str(), "kd %d %f", &motor, &value) == 2) {
            if (motor >= 0 && motor < MOTOR_COUNT) {
                motors[motor].kd = value;
                Serial.print("Motor ");
                Serial.print(motor);
                Serial.print(" Kd = ");
                Serial.println(value);
            } else {
                Serial.println("Invalid motor number");
            }
        }

        // print motor angle
        else if (sscanf(command.c_str(), "a %d", &motor) == 1) {
            if (motor >= 0 && motor < MOTOR_COUNT) {
                uint8_t requestBits = 1 << motor;
                
                Serial1.write(REQUEST_ENCODERS);
                Serial1.write(requestBits);

                uint32_t start = micros();
                uint8_t succesBits = 0b00000000;

                while(!Serial1.available() && (micros() - start) < 11){

                }

                if(Serial1.available() < 1){
                    Serial.println("uhel nebyl nacten");
                    return;
                }

                succesBits = Serial1.read();

                for(int i = 0; i < MOTOR_COUNT; i++){
                    if(succesBits & (1 << i)){
                        start = micros();

                        while(Serial1.available() < 2 && (micros() - start) < 22){

                        }

                        if(Serial1.available() < 2) return;
                        uint16_t highByte = Serial1.read();
                        uint16_t lowByte = Serial1.read();
                        uint16_t rawAngle = (highByte << 8) | lowByte;
                        float angle = rawAngle * 360 / 4095;

                        float delta = angle - motors[i].encoderAngle;
                        // Unwrap 360° -> 0°
                        if (delta > 180.0f) delta -= 360.0f;
                        // Unwrap 0° -> 360°
                        if (delta < -180.0f) delta += 360.0f;
                        motors[i].position += delta;
                        motors[i].encoderAngle = angle;

                        Serial.println("uhel:");
                        Serial.println(angle);
                    }
                }
            } else {
                Serial.println("Invalid motor number");
            }
        }

        // print how much motor overshot targeted position
        else if (sscanf(command.c_str(), "pe %d", &motor) == 1) {
            if (motor >= 0 && motor < MOTOR_COUNT) {
                Serial.print("Motor ");
                Serial.print(motor);
                Serial.print(" error max = ");
                Serial.println(motors[motor].positionErrorMax);
            } else {
                Serial.println("Invalid motor number");
            }
        }

        // print targeted position of motor
        else if (sscanf(command.c_str(), "tp %d", &motor) == 1) {
            if (motor >= 0 && motor < MOTOR_COUNT) {
                Serial.print("Motor ");
                Serial.print(motor);
                Serial.print(" target position = ");
                Serial.println(motors[motor].targetPosition);
            } else {
                Serial.println("Invalid motor number");
            }
        }

        // initialize uart connection with esp
        if(command == "uart"){
            initializeUART(1000);
        }

        //set bool debug in esp as true
        if(command == "debug"){
            requestUART(REQUEST_DEBUG, 0, {});
        }

        else {
            Serial.println("Unknown command");
        }
    }
}