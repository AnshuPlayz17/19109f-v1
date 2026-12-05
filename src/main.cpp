#include "main.h"
#include "robot_config.hpp"
#include "drive.hpp"
#include "autons.hpp"

#include <algorithm>
#include <cstdlib>

namespace {

// Treat small stick values as zero.
int applyDeadband(int value) {
    return std::abs(value) < DRIVE_DEADBAND ? 0 : value;
}

// ----- Drive -----------------------------------------------------------------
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

void setClaw(bool closed) {
    clawClosed = closed;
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

// ----- Screens ---------------------------------------------------------------
// Controller: line 1 = build, line 2 = claw, line 3 = picked auto.
// The controller only takes one line every 50 ms, so this prints one line at a
// time, over and over. If the screen says CLOSED but the claw is open, flip
// CLAW_SOLENOID_ON_MEANS_CLOSED.
void screenLoop() {
    int line = 0;
    while (true) {
        switch (line) {
            case 0: master.print(0, 0, "Build %d        ", BUILD_NUMBER); break;
            case 1: master.print(1, 0, clawClosed ? "Claw CLOSED    " : "Claw OPEN      "); break;
            case 2: master.print(2, 0, "%-15s", selectedAutonName()); break;
        }
        pros::lcd::print(0, "19109F  build %d", BUILD_NUMBER);
        pros::lcd::print(1, "%s", selectedAutonName());

        line = (line + 1) % 3;
        pros::delay(CONTROLLER_SCREEN_DELAY_MS);
    }
}

}  // namespace

void initialize() {
    pros::lcd::initialize();
    cascadeLift.set_brake_mode_all(LIFT_BRAKE_MODE);
    setClaw(CLAW_CLOSED_AT_BOOT);
    startAutonSelector();
    static pros::Task screenTask(screenLoop, "screens");
}

void disabled() {}

void competition_initialize() {}

void autonomous() {
    setDriveBrakeMode(AUTON_BRAKE_MODE);
    runSelectedAuton();
}

void opcontrol() {
    setDriveBrakeMode(DRIVER_BRAKE_MODE);

    while (true) {
        updateDrive();
        readMechanismButtons();
        updateCascadeAndScore();

        pros::delay(DRIVER_LOOP_DELAY_MS);
    }
}
