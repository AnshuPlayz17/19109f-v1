#pragma once
#include "api.h"

// Power to each side, -127 to 127. Runs all 3 motors on that side.
void setDrive(int leftPower, int rightPower);
// Stop all drive motors using the current brake mode.
void stopDrive();
void setDriveBrakeMode(pros::MotorBrake mode);

// Autonomous moves. Each one waits until it's done (or times out), then pauses.
void driveInches(double inches);       // positive = forward, negative = backward
void turnLeftDegrees(double degrees);  // positive = left, negative = right
