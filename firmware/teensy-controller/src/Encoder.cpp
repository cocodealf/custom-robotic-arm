// this file is not used anymore, all encoder comunication was moved to esp
#include <Arduino.h>
#include <Wire.h>

#include "Motor.h"
#include "Encoder.h"

namespace {
constexpr uint8_t AS5600_ADDRESS = 0x36;
constexpr uint8_t TCA_ADDRESS = 0x70;
}

// set i2c multiplexer to chanel with target encoder
void selectMuxChannel(uint8_t channel) {
    Wire.beginTransmission(TCA_ADDRESS);
    Wire.write(1 << channel);
    Wire.endTransmission();
}

// reed angle on encoder (0-4095)
uint16_t readAS5600() {
    Wire.beginTransmission(AS5600_ADDRESS);
    Wire.write(0x0C);

    if (Wire.endTransmission(false) != 0) return -1;

    Wire.requestFrom(AS5600_ADDRESS, 2);

    if (Wire.available() < 2) return 0;

    uint16_t highByte = Wire.read();
    uint16_t lowByte = Wire.read();

    return (highByte << 8) | lowByte;
}

// read starting position of every encoder after the robotic arm is turned on
void initializeEncoders() {
    for (int i = 0; i < MOTOR_COUNT; i++) {
        selectMuxChannel(i);

        uint16_t rawAngle = readAS5600();
        float angle = rawAngle * 360.0f / 4096.0f;

        motors[i].position = angle;
        motors[i].encoderAngle = angle;
        targetPositions[i] = angle;
    }
}

// reed encoder end calculate change of position and speed
void getPosition(float dt) {
    for (int i = 0; i < MOTOR_COUNT; i++) {
        selectMuxChannel(i);

        uint16_t rawAngle = readAS5600();
        float newAngle = rawAngle * 360.0f / 4096.0f;
        float delta = newAngle - motors[i].encoderAngle;

        // Unwrap 360° -> 0°
        if (delta > 180.0f) delta -= 360.0f;

        // Unwrap 0° -> 360°
        if (delta < -180.0f) delta += 360.0f;

        motors[i].position += delta;
        motors[i].velocity = delta / dt;
        motors[i].encoderAngle = newAngle;
    }
}
