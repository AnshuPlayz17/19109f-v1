#include "main.h"
#include "robot_config.hpp"

#include <algorithm>
#include <cstdint>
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

// ----- Drive -----------------------------------------------------------------
// Power to each side, -127 to 127. Runs all 3 motors on that side.
void setDrive(int leftPower, int rightPower) {
    leftDrive.move(leftPower);
    leftDrive55W.move(leftPower);
    rightDrive.move(rightPower);
    rightDrive55W.move(rightPower);
}

void setDriveBrakeMode(pros::MotorBrake mode) {
    leftDrive.set_brake_mode_all(mode);
    leftDrive55W.set_brake_mode_all(mode);
    rightDrive.set_brake_mode_all(mode);
    rightDrive55W.set_brake_mode_all(mode);
}

// Split arcade: left stick up/down = forward/back, right stick left/right = turn.
void updateDrive() {
    const int forward = applyDeadband(master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y));
    const int turn    = applyDeadband(master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X));

    setDrive(std::clamp(forward + turn, -127, 127),
             std::clamp(forward - turn, -127, 127));
}

// ----- Claw ------------------------------------------------------------------
// One solenoid: on/off picks closed/open (see CLAW_SOLENOID_ON_MEANS_CLOSED).
bool clawClosed = CLAW_CLOSED_AT_BOOT;
bool clawScreenNeedsUpdate = true;  // show the claw state on the controller

void setClaw(bool closed) {
    clawClosed = closed;
    clawScreenNeedsUpdate = true;
    clawSolenoid.set_value(closed == CLAW_SOLENOID_ON_MEANS_CLOSED);
}

// ----- R2 score macro (state machine) ----------------------------------------
// Step Idle:     not running.
// Step Lowering: R2 is held, cascade lowers. Letting go of R2 opens the claw
//                and ends the macro.
enum class ScoreStep { Idle, Lowering };
ScoreStep scoreStep = ScoreStep::Idle;

// Manual cascade direction from L1/L2: 1 = up, -1 = down, 0 = none.
int liftManualDirection = 0;

// Reads the buttons that start or cancel things. Newest press wins.
void readMechanismButtons() {
    using namespace pros;

    // L1 / L2: manual cascade. Cancels the score macro.
    if (master.get_digital_new_press(E_CONTROLLER_DIGITAL_L1)) {
        liftManualDirection = 1;
        scoreStep = ScoreStep::Idle;
    }
    if (master.get_digital_new_press(E_CONTROLLER_DIGITAL_L2)) {
        liftManualDirection = -1;
        scoreStep = ScoreStep::Idle;
    }

    // R1: toggle the claw (closed <-> open). Cancels the score macro, since it moves the claw.
    if (master.get_digital_new_press(E_CONTROLLER_DIGITAL_R1)) {
        setClaw(!clawClosed);
        scoreStep = ScoreStep::Idle;
    }

    // R2: start the score macro. Takes over the cascade from L1/L2.
    if (master.get_digital_new_press(E_CONTROLLER_DIGITAL_R2)) {
        scoreStep = ScoreStep::Lowering;
        liftManualDirection = 0;
    }

    // If both L1 and L2 are held and the newest is let go, hand back to the other.
    const bool l1Held = master.get_digital(E_CONTROLLER_DIGITAL_L1);
    const bool l2Held = master.get_digital(E_CONTROLLER_DIGITAL_L2);
    if (liftManualDirection == 1 && !l1Held)  liftManualDirection = l2Held ? -1 : 0;
    if (liftManualDirection == -1 && !l2Held) liftManualDirection = l1Held ? 1 : 0;
}

// Runs one step of the score macro, or manual control, for the cascade.
void updateCascadeAndScore() {
    if (scoreStep == ScoreStep::Lowering) {
        if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
            cascadeLift.move(-LIFT_SCORE_POWER);    // step 1: lower while held
            return;
        }
        setClaw(false);                              // step 2: R2 let go -> open claw
        scoreStep = ScoreStep::Idle;                 // done
    }

    if (liftManualDirection != 0) {
        cascadeLift.move(liftManualDirection * LIFT_MANUAL_POWER);
    } else {
        cascadeLift.brake();  // hold where it is (LIFT_BRAKE_MODE)
    }
}

// Controller line 2 shows what the code is telling the claw to do.
// If the screen says CLOSED but the claw is open, flip CLAW_SOLENOID_ON_MEANS_CLOSED.
void updateClawScreen() {
    static std::uint32_t lastPrintMs = 0;
    const std::uint32_t now = pros::millis();
    if (!clawScreenNeedsUpdate || now - lastPrintMs < CONTROLLER_SCREEN_DELAY_MS) return;

    master.print(1, 0, clawClosed ? "Claw CLOSED" : "Claw OPEN  ");
    lastPrintMs = now;
    clawScreenNeedsUpdate = false;
}

}  // namespace

void initialize() {
    pros::lcd::initialize();
    cascadeLift.set_brake_mode_all(LIFT_BRAKE_MODE);
    setClaw(CLAW_CLOSED_AT_BOOT);
    showBuildNumber();
}

void disabled() {}

void competition_initialize() {}

void autonomous() {
    setDriveBrakeMode(AUTON_BRAKE_MODE);
}

void opcontrol() {
    setDriveBrakeMode(DRIVER_BRAKE_MODE);

    // Print again here in case the controller wasn't connected at boot.
    showBuildNumber();
    pros::delay(CONTROLLER_SCREEN_DELAY_MS);  // let the build number print first
    clawScreenNeedsUpdate = true;

    while (true) {
        updateDrive();
        readMechanismButtons();
        updateCascadeAndScore();
        updateClawScreen();

        pros::delay(DRIVER_LOOP_DELAY_MS);
    }
}
