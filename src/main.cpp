#include "main.h"
#include "robot_config.hpp"

#include <algorithm>
#include <cstdlib>

namespace {

// Treat small stick values as zero.
int applyDeadband(int value) {
    return std::abs(value) < DRIVE_DEADBAND ? 0 : value;
}

// Print the build number on the controller and the brain screen.
void showBuildNumber() {
    master.print(0, 0, "Build %d", BUILD_NUMBER);
    pros::lcd::print(0, "19109F  build %d", BUILD_NUMBER);
}

// Split arcade: left stick up/down = forward/back, right stick left/right = turn.
void updateDrive() {
    const int forward = applyDeadband(master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y));
    const int turn    = applyDeadband(master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X));

    leftDrive.move(std::clamp(forward + turn, -127, 127));
    rightDrive.move(std::clamp(forward - turn, -127, 127));
}

}  // namespace

void initialize() {
    pros::lcd::initialize();
    showBuildNumber();
}

void disabled() {}

void competition_initialize() {}

void autonomous() {
    leftDrive.set_brake_mode_all(AUTON_BRAKE_MODE);
    rightDrive.set_brake_mode_all(AUTON_BRAKE_MODE);
}

void opcontrol() {
    leftDrive.set_brake_mode_all(DRIVER_BRAKE_MODE);
    rightDrive.set_brake_mode_all(DRIVER_BRAKE_MODE);

    // Print again here in case the controller wasn't connected at boot.
    showBuildNumber();

    while (true) {
        updateDrive();

        // Mechanism macros (state machines) will go here, one per mechanism.

        pros::delay(DRIVER_LOOP_DELAY_MS);
    }
}
