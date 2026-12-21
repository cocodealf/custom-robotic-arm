#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>

void initializeEncoders();
void selectMuxChannel(uint8_t channel);
uint16_t readAS5600();
void getPosition(float dt);

#endif
