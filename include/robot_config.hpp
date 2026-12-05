#pragma once
// =============================================================================
//  19109F robot configuration: every port and tuning number lives here.
//  Change numbers here, not in main.cpp.
// =============================================================================
#include "api.h"

// ----- Build number ----------------------------------------------------------
// Shown on the controller and the brain screen at boot, so you can tell which
// code is on the robot. Raise it by 1 with every change.
constexpr int BUILD_NUMBER = 11;

// ----- Motor ports -----------------------------------------------------------
// A negative port means that motor runs reversed (the PROS 4 convention).
constexpr int LEFT_BACK_DRIVE_PORT   = -20;
constexpr int LEFT_FRONT_DRIVE_PORT  = -19;
constexpr int RIGHT_BACK_DRIVE_PORT  =   1;
constexpr int RIGHT_FRONT_DRIVE_PORT =   6;

// 5.5W drive motors (one per side, 200 rpm).
constexpr int LEFT_55W_DRIVE_PORT  = -10;  // reversed (checked on robot)
constexpr int RIGHT_55W_DRIVE_PORT = 11;

// Cascade lift motors. If L1 moves the lift DOWN, flip both signs.
constexpr int LEFT_CASCADE_PORT  =  8;
constexpr int RIGHT_CASCADE_PORT = -9;

// ----- Drivetrain hardware ---------------------------------------------------
constexpr pros::MotorGears DRIVE_GEARSET = pros::MotorGears::blue;  // 11W motors: blue cartridge
constexpr pros::MotorGears DRIVE_55W_GEARSET = pros::MotorGears::green;  // 5.5W motors: 200 rpm
constexpr double DRIVE_MOTOR_RPM        = 600.0;  // blue cartridge speed
constexpr double DRIVE_MOTOR_GEAR_TEETH = 36.0;   // gear on the motor
constexpr double DRIVE_WHEEL_GEAR_TEETH = 60.0;   // gear on the wheel
constexpr double DRIVE_GEAR_RATIO = DRIVE_MOTOR_GEAR_TEETH / DRIVE_WHEEL_GEAR_TEETH;  // 0.6
constexpr double DRIVE_WHEEL_RPM  = DRIVE_MOTOR_RPM * DRIVE_GEAR_RATIO;               // 360 rpm
constexpr double DRIVE_WHEEL_DIAMETER_IN = 3.25;  // 2 omni + 1 traction per side, all 3.25"

// ----- Driver control tuning -------------------------------------------------
// Stick values run from -127 to 127. Values smaller than this count as 0,
// so the robot doesn't creep when the sticks are let go.
constexpr int DRIVE_DEADBAND = 10;

// Coast in driver control (smooth to drive), brake in autonomous (stops exactly).
constexpr pros::MotorBrake DRIVER_BRAKE_MODE = pros::MotorBrake::coast;
constexpr pros::MotorBrake AUTON_BRAKE_MODE  = pros::MotorBrake::brake;

// How often the driver loop runs, in milliseconds.
constexpr int DRIVER_LOOP_DELAY_MS = 10;

// The controller screen ignores updates sent faster than this (ms).
constexpr int CONTROLLER_SCREEN_DELAY_MS = 50;

// ----- Cascade lift tuning --------------------------------------------------
constexpr pros::MotorGears LIFT_GEARSET = pros::MotorGears::green;  // green 200 rpm cartridge
// Power while L1 / L2 is held, 0 to 127 (127 = full). Not confirmed yet.
constexpr int LIFT_MANUAL_POWER = 127;
// Power while R2 (score) lowers the cascade, 0 to 127. Not confirmed yet.
constexpr int LIFT_SCORE_POWER = 127;
// What the lift does when no arrow is held. Hold keeps it from sliding down.
constexpr pros::MotorBrake LIFT_BRAKE_MODE = pros::MotorBrake::hold;

// ----- Claw piston -----------------------------------------------------------
// One piston, two solenoid wires: one on port B, one on port H.
// If the claw opens when it should close (e.g. R2 let go CLOSES it), swap the two ports here.
constexpr char CLAW_CLOSE_SOLENOID_PORT = 'B';  // on = push the claw closed (checked on robot, build 7)
constexpr char CLAW_OPEN_SOLENOID_PORT  = 'H';  // on = push the claw open
constexpr bool CLAW_CLOSED_AT_BOOT = false;     // claw starts open, ready to grab

// ----- Devices (created in src/robot_config.cpp) ----------------------------
extern pros::Controller master;
extern pros::MotorGroup leftDrive;
extern pros::MotorGroup rightDrive;
extern pros::MotorGroup leftDrive55W;
extern pros::MotorGroup rightDrive55W;
extern pros::MotorGroup cascadeLift;
extern pros::adi::DigitalOut clawCloseSolenoid;
extern pros::adi::DigitalOut clawOpenSolenoid;
