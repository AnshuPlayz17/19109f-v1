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

// ----- Cascade lift --------------------------------------------------------
// Direction the arrows are asking for: 1 = up, -1 = down, 0 = none.
int liftManualDirection = 0;

// Up arrow = lift up, down arrow = lift down.
// If both are held, the newest press wins. Letting go of the newest one hands
// control back to the other arrow if it's still held.
// Later, any lift macro will be cancelled here when an arrow is pressed.
void updateLift() {
    const bool upHeld   = master.get_digital(pros::E_CONTROLLER_DIGITAL_UP);
    const bool downHeld = master.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN);

    if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP))   liftManualDirection = 1;
    if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)) liftManualDirection = -1;

    if (liftManualDirection == 1 && !upHeld)    liftManualDirection = downHeld ? -1 : 0;
    if (liftManualDirection == -1 && !downHeld) liftManualDirection = upHeld ? 1 : 0;

    if (liftManualDirection != 0) {
        cascadeLift.move(liftManualDirection * LIFT_MANUAL_POWER);
    } else {
        cascadeLift.brake();  // uses LIFT_BRAKE_MODE (hold)
    }
}

}  // namespace

void initialize() {
    pros::lcd::initialize();
    cascadeLift.set_brake_mode_all(LIFT_BRAKE_MODE);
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
        updateLift();

        // Mechanism macros (state machines) will go here, one per mechanism.

        pros::delay(DRIVER_LOOP_DELAY_MS);
    }
}
