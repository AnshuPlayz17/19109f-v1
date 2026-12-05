#include "drive.hpp"
#include "robot_config.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

void setDrive(int leftPower, int rightPower) {
    leftDrive.move(leftPower);
    leftDrive55W.move(leftPower);
    rightDrive.move(rightPower);
    rightDrive55W.move(rightPower);
}

void stopDrive() {
    leftDrive.brake();
    leftDrive55W.brake();
    rightDrive.brake();
    rightDrive55W.brake();
}

void setDriveBrakeMode(pros::MotorBrake mode) {
    leftDrive.set_brake_mode_all(mode);
    leftDrive55W.set_brake_mode_all(mode);
    rightDrive.set_brake_mode_all(mode);
    rightDrive55W.set_brake_mode_all(mode);
}

namespace {

constexpr double PI = 3.14159265358979;

// Distance is measured with the 11W motors' built-in encoders (in degrees).
double motorDegreesToInches(double motorDegrees) {
    return motorDegrees / 360.0 * DRIVE_GEAR_RATIO * PI * DRIVE_WHEEL_DIAMETER_IN;
}

double averageInches(pros::MotorGroup& group) {
    const std::vector<double> positions = group.get_position_all();
    if (positions.empty()) return 0.0;
    double sum = 0.0;
    for (double p : positions) sum += p;
    return motorDegreesToInches(sum / positions.size());
}

void resetDriveEncoders() {
    leftDrive.tare_position_all();
    rightDrive.tare_position_all();
}

// Turn a wanted power into one the motors can use: no more than maxPower,
// and no less than minPower so the robot doesn't stall just short of the target.
int limitPower(double power, int maxPower, int minPower) {
    int p = static_cast<int>(std::lround(std::clamp(power, -double(maxPower), double(maxPower))));
    if (p > 0 && p < minPower) p = minPower;
    if (p < 0 && p > -minPower) p = -minPower;
    return p;
}

void finishMove() {
    stopDrive();
    pros::delay(AUTON_PAUSE_MS);
}

}  // namespace

void driveInches(double inches) {
    resetDriveEncoders();
    const std::uint32_t startMs = pros::millis();

    while (true) {
        const double traveled = (averageInches(leftDrive) + averageInches(rightDrive)) / 2.0;
        const double error = inches - traveled;
        if (std::fabs(error) <= AUTON_DRIVE_TOLERANCE_IN) break;
        if (pros::millis() - startMs >= AUTON_MOVE_TIMEOUT_MS) break;

        const int power = limitPower(AUTON_DRIVE_KP * error, AUTON_DRIVE_MAX_POWER, AUTON_DRIVE_MIN_POWER);
        setDrive(power, power);
        pros::delay(AUTON_LOOP_DELAY_MS);
    }
    finishMove();
}

void turnLeftDegrees(double degrees) {
    resetDriveEncoders();
    const std::uint32_t startMs = pros::millis();

    while (true) {
        // Turning left: right side goes forward, left side goes backward.
        const double sideTravel = (averageInches(rightDrive) - averageInches(leftDrive)) / 2.0;
        const double turnedDeg = sideTravel / (PI * DRIVE_TRACK_WIDTH_IN) * 360.0;
        const double error = degrees - turnedDeg;
        if (std::fabs(error) <= AUTON_TURN_TOLERANCE_DEG) break;
        if (pros::millis() - startMs >= AUTON_MOVE_TIMEOUT_MS) break;

        const int power = limitPower(AUTON_TURN_KP * error, AUTON_TURN_MAX_POWER, AUTON_TURN_MIN_POWER);
        setDrive(-power, power);
        pros::delay(AUTON_LOOP_DELAY_MS);
    }
    finishMove();
}
