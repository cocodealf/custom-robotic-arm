#include <Arduino.h>
#include <Wire.h>
#include "Encoders.h"

#define ERROR_I2C 0b00000001
#define ERROR_MAGNET_MISSING 0b00000010
#define ERROR_MAGNET_WEAK 0b00000100
#define ERROR_MAGNET_STRONG 0b00001000

namespace {
constexpr uint8_t AS5600_ADDRESS = 0x36;
constexpr uint8_t TCA_ADDRESS = 0x70;
}

Encoder encoders[ENCODER_COUNT] = {
    {
        .muxChannel = 5,
        .rawAngle = 0,
        .angle = 0.0f,
        .error = 0b00000000,
        .period = 0,
    },
    {
        .muxChannel = 3,
        .rawAngle = 0,
        .angle = 0.0f,
        .error = 0b00000000,
        .period = 0,
    },
    {
        .muxChannel = 2,
        .rawAngle = 0,
        .angle = 0.0f,
        .error = 0b00000000,
        .period = 0,
    },
    {
        .muxChannel = 0,
        .rawAngle = 0,
        .angle = 0.0f,
        .error = 0b00000000,
        .period = 0,
    },
    {
        .muxChannel = 1,
        .rawAngle = 0,
        .angle = 0.0f,
        .error = 0b00000000,
        .period = 0,
    },
    {
        .muxChannel = 5,
        .rawAngle = 0,
        .angle = 0.0f,
        .error = 0b00000000,
        .period = 0,
    }
};

// set i2c multiplexer to chanel with target encoder
void selectMuxChannel(uint8_t channel) {
    Wire.beginTransmission(TCA_ADDRESS);
    Wire.write(1 << channel);
    Wire.endTransmission();
}

// Přečte pozici z enkodéru (0–4096).
/*int readAS5600() {
    Wire.beginTransmission(AS5600_ADDRESS);
    Wire.write(0x0C);

    if (Wire.endTransmission(false) != 0) return -1;

    Wire.requestFrom(AS5600_ADDRESS, 2);

    if (Wire.available() < 2) return 0;

    uint16_t highByte = Wire.read();
    uint16_t lowByte = Wire.read();

    return (highByte << 8) | lowByte;
}*/

// reed angle on encoder (0-4095), errors in magnet placement and i2c communication
bool readAS5600(uint8_t encoderIndex, bool debug) {
    if (encoderIndex >= ENCODER_COUNT) {
        return false;
    }

    selectMuxChannel(encoders[encoderIndex].muxChannel);

    encoders[encoderIndex].error = 0b00000000; // Clear error bits

    // 1. Kontrola magnetu - STATUS register
    if(debug){
        Wire.beginTransmission(AS5600_ADDRESS);
        Wire.write(0x0B);

        if (Wire.endTransmission(false) != 0) {
            encoders[encoderIndex].error |= ERROR_I2C;
            return false;
        }

        Wire.requestFrom(AS5600_ADDRESS, 1);

        if (Wire.available() < 1) {
            encoders[encoderIndex].error |= ERROR_I2C;
            return false;
        }

        uint8_t status = Wire.read();

        // Bit 5 = MD (Magnet detected)
        // Bit 4 = ML (Magnet too weak)
        // Bit 3 = MH (Magnet too strong)

        if (!(status & 0x20)) {
            encoders[encoderIndex].error |= ERROR_MAGNET_MISSING;
        }

        if (status & 0x10) {
            encoders[encoderIndex].error |= ERROR_MAGNET_WEAK;
        }

        if (status & 0x08) {
            encoders[encoderIndex].error |= ERROR_MAGNET_STRONG;
        }
    }

    Wire.beginTransmission(AS5600_ADDRESS);
    Wire.write(0x0C); // Address of the angle register

    if (Wire.endTransmission(false) != 0) {
        encoders[encoderIndex].error |= ERROR_I2C; // Set error bit
        return false;
    }

    Wire.requestFrom(AS5600_ADDRESS, 2);

    if (Wire.available() < 2) {
        encoders[encoderIndex].error |= ERROR_I2C; // Set error bit
        return false;
    }

    uint16_t highByte = Wire.read();
    uint16_t lowByte = Wire.read();

    encoders[encoderIndex].rawAngle = (highByte << 8) | lowByte;
    //encoders[encoderIndex].angle = encoders[encoderIndex].rawAngle * 360.0f / 4096.0f;
    return true;
}