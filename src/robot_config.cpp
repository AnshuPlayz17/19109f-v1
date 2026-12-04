#include "robot_config.hpp"

pros::Controller master(pros::E_CONTROLLER_MASTER);

pros::MotorGroup leftDrive({LEFT_BACK_DRIVE_PORT, LEFT_FRONT_DRIVE_PORT}, DRIVE_GEARSET);
pros::MotorGroup rightDrive({RIGHT_BACK_DRIVE_PORT, RIGHT_FRONT_DRIVE_PORT}, DRIVE_GEARSET);
