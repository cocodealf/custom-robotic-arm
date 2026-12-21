#ifndef ENCODERS_H
#define ENCODERS_H

#include <Arduino.h>
#include <stdint.h>

constexpr int ENCODER_COUNT = 6;

struct Encoder {
    uint8_t muxChannel;
    uint16_t rawAngle;
    float angle;
    uint8_t error;
    uint8_t period;
};

extern Encoder encoders[ENCODER_COUNT];

void selectMuxChannel(uint8_t channel);
bool readAS5600(uint8_t encoderIndex, bool debug);

#endif
