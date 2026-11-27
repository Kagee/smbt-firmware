#pragma once

#include <Arduino.h>
#include <driver/gpio.h>

namespace BoardConfig {

// Open Green Energy SMBT V3.0 schematic, rev. 1.0, and upstream sketch.
// Copyright (c) 2026 Open Green Energy, CC BY-NC-SA 4.0 (see LICENCE).
constexpr uint8_t chargerEnablePin = D2;
constexpr uint8_t loadPwmPin = D8;
constexpr uint8_t outputOffLevel = LOW;  // Both controls are active HIGH.
constexpr uint8_t outputOnLevel = HIGH;

static_assert(chargerEnablePin == 4 && loadPwmPin == 8, "Select the Seeed XIAO ESP32-C3");

constexpr uint8_t loadPwmResolutionBits = 8;
constexpr uint32_t loadPwmFrequencyHz = 1000;  // Arduino-ESP32 analogWrite default.
constexpr uint8_t loadPwmOffDuty = 0;
constexpr uint8_t loadPwmDutyCounts[] = {loadPwmOffDuty, 4, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
constexpr uint16_t loadNominalCurrentMilliamps[] = {0, 50, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000};

constexpr uint8_t batteryAdcPin = A0;
constexpr uint8_t referenceAdcPin = A1;
static_assert(batteryAdcPin == 2 && referenceAdcPin == 3, "Check the XIAO ADC aliases");

constexpr uint8_t adcResolutionBits = 12;
constexpr adc_attenuation_t adcAttenuation = ADC_11db;  // Arduino-ESP32 default.
constexpr uint16_t adcSampleCount = 100;
constexpr uint16_t adcSampleDelayMs = 2;
constexpr float referenceVolts = 1.227f;  // Upstream LM385 calibration value.
constexpr float batteryDividerUpperOhms = 200000.0f;
constexpr float batteryDividerLowerOhms = 100000.0f;

constexpr float minimumChargeVolts = 2.5f;
constexpr float measuredChargeCutoffVolts = 4.18f;

inline void initializeOutputsOff() {
    constexpr auto chargerGpio = static_cast<gpio_num_t>(chargerEnablePin);
    constexpr auto loadGpio = static_cast<gpio_num_t>(loadPwmPin);

    // Preload the GPIO output latches before enabling either driver.
    gpio_set_level(chargerGpio, outputOffLevel);
    gpio_set_level(loadGpio, outputOffLevel);
    gpio_set_direction(chargerGpio, GPIO_MODE_OUTPUT);
    gpio_set_direction(loadGpio, GPIO_MODE_OUTPUT);
}

}  // namespace BoardConfig
