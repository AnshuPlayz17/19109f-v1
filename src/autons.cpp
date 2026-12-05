#include "autons.hpp"
#include "drive.hpp"
#include "robot_config.hpp"

namespace {

// ----- Auto 1 ----------------------------------------------------------------
// Claw stays open (it starts open). Lift doesn't move.
void auto1() {
    driveInches(AUTO1_FORWARD_1_IN);      // 1. forward 10 in
    turnLeftDegrees(AUTO1_TURN_LEFT_DEG); // 2. turn left 180
    driveInches(AUTO1_FORWARD_2_IN);      // 3. forward 12 in
    driveInches(-AUTO1_BACKWARD_1_IN);    // 4. back 9 in
    driveInches(AUTO1_FORWARD_3_IN);      // 5. forward 12 in
    driveInches(-AUTO1_BACKWARD_2_IN);    // 6. back 6 in
}

// ----- List of autos ---------------------------------------------------------
// To add an auto later, write its function above and add a line here.
struct Auton {
    const char* name;
    void (*run)();
};

const Auton AUTONS[] = {
    {"Auto 1", auto1},
};
constexpr int AUTON_COUNT = sizeof(AUTONS) / sizeof(AUTONS[0]);

int selectedIndex = 0;

void selectorLoop() {
    using namespace pros;
    while (true) {
        const bool aAndBHeld = master.get_digital(E_CONTROLLER_DIGITAL_A) &&
                               master.get_digital(E_CONTROLLER_DIGITAL_B);
        // Read the arrows every time so a press made before A + B doesn't count later.
        const bool next = master.get_digital_new_press(E_CONTROLLER_DIGITAL_RIGHT) |
                          master.get_digital_new_press(E_CONTROLLER_DIGITAL_UP);
        const bool prev = master.get_digital_new_press(E_CONTROLLER_DIGITAL_LEFT) |
                          master.get_digital_new_press(E_CONTROLLER_DIGITAL_DOWN);

        if (aAndBHeld && !competition::is_autonomous()) {
            if (next) selectedIndex = (selectedIndex + 1) % AUTON_COUNT;
            if (prev) selectedIndex = (selectedIndex + AUTON_COUNT - 1) % AUTON_COUNT;
        }
        delay(AUTO_SELECTOR_LOOP_DELAY_MS);
    }
}

}  // namespace

void runSelectedAuton() {
    AUTONS[selectedIndex].run();
}

const char* selectedAutonName() {
    return AUTONS[selectedIndex].name;
}

void startAutonSelector() {
    static pros::Task selectorTask(selectorLoop, "auto selector");
}
