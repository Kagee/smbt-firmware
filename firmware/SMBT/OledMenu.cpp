#include "OledMenu.h"

#include <Adafruit_SSD1306.h>
#include <Wire.h>

#include "BoardConfig.h"

namespace {

constexpr unsigned long blinkIntervalMs = 750;
constexpr int cursorY = 53;
constexpr int cursorWidth = 6;
Adafruit_SSD1306 display(BoardConfig::oledWidth, BoardConfig::oledHeight, &Wire, BoardConfig::oledResetPin);
bool displayReady = false;
bool cursorVisible = true;
unsigned long lastBlinkMs = 0;

void printCentered(const char* line, int16_t y) {
    int16_t xOffset, yOffset;
    uint16_t width, height;
    display.getTextBounds(line, 0, 0, &xOffset, &yOffset, &width, &height);
    display.setCursor((BoardConfig::oledWidth - width) / 2 - xOffset, y);
    display.print(line);
}

void drawCursor() {
    display.fillRect((BoardConfig::oledWidth - cursorWidth) / 2, cursorY, cursorWidth, 8,
                     cursorVisible ? SSD1306_WHITE : SSD1306_BLACK);
    display.display();
}

}  // namespace

void OledMenu::beginIdleScreen() {
    if (!Wire.begin(BoardConfig::oledSdaPin, BoardConfig::oledSclPin)) {
        return;
    }
    Wire.beginTransmission(BoardConfig::oledAddress);
    if (Wire.endTransmission() != 0 ||
        !display.begin(SSD1306_SWITCHCAPVCC, BoardConfig::oledAddress, false, false)) {
        return;
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    printCentered("smbt-firmware", 3);
    printCentered("v. 0.0.1", 13);
    printCentered("idle test screen", 23);
    printCentered("are you waiting", 33);
    printCentered("for something?", 43);
    drawCursor();
    lastBlinkMs = millis();
    displayReady = true;
}

void OledMenu::updateIdleScreen() {
    const unsigned long now = millis();
    if (!displayReady || now - lastBlinkMs < blinkIntervalMs) {
        return;
    }

    lastBlinkMs = now;
    cursorVisible = !cursorVisible;
    drawCursor();
}
