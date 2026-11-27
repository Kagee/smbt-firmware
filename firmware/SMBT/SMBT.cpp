#include "BoardConfig.h"
#include "OledMenu.h"

void setup() {
    // Turn off the charger and load
    BoardConfig::initializeOutputsOff();
    // Initialize the OLED and show an idle screen
    OledMenu::beginIdleScreen();
}

void loop() {
    // Update the blinking cursor and yield between checks.
    OledMenu::updateIdleScreen();
    delay(10);
}
