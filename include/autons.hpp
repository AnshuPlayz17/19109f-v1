#pragma once

// Runs the auto picked with the selector.
void runSelectedAuton();
// Name of the picked auto, for the screens (e.g. "Auto 1").
const char* selectedAutonName();
// Starts the background task: hold A + B and press an arrow to switch autos.
void startAutonSelector();
