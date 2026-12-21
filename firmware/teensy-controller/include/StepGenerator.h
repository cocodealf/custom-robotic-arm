#ifndef STEP_GENERATOR_H
#define STEP_GENERATOR_H

#include <IntervalTimer.h>
#include "Motor.h"

extern IntervalTimer stepTimer;

void updateStepRate(Motor &motor);
void stepTimerISR();

#endif
