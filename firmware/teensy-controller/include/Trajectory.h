#ifndef TRAJECTORY_H
#define TRAJECTORY_H

#include "Motor.h"

float calculateTrajectoryTime(Motor &motor, float targetPosition);
void newTrajectory();
void updateTrajectory(Motor &motor);

#endif
