#include "robot_config.hpp"

pros::Controller master(pros::E_CONTROLLER_MASTER);

pros::MotorGroup leftDrive({LEFT_BACK_DRIVE_PORT, LEFT_FRONT_DRIVE_PORT}, DRIVE_GEARSET);
pros::MotorGroup rightDrive({RIGHT_BACK_DRIVE_PORT, RIGHT_FRONT_DRIVE_PORT}, DRIVE_GEARSET);
pros::MotorGroup leftDrive55W({LEFT_55W_DRIVE_PORT}, DRIVE_55W_GEARSET);
pros::MotorGroup rightDrive55W({RIGHT_55W_DRIVE_PORT}, DRIVE_55W_GEARSET);

pros::MotorGroup cascadeLift({LEFT_CASCADE_PORT, RIGHT_CASCADE_PORT}, LIFT_GEARSET);

pros::adi::DigitalOut clawCloseSolenoid(CLAW_CLOSE_SOLENOID_PORT, CLAW_CLOSED_AT_BOOT);
pros::adi::DigitalOut clawOpenSolenoid(CLAW_OPEN_SOLENOID_PORT, !CLAW_CLOSED_AT_BOOT);
