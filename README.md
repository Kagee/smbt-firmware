# Kagee’s Firmware

Arduino C++ firmware starter for the Open Green Energy DIY Smart Multipurpose Battery Tester V3 with a Seeed XIAO ESP32-C3. Planned modes include Charge, Discharge, Analyze, and Internal Resistance, with an OLED interface and USB serial logging.

## Get started

1. Extract the ZIP and open the `smbt-firmware` folder in VS Code. It contains `AGENTS.md` for Codex and extension recommendations for Codex and PlatformIO.
2. Read [PROJECT.md](PROJECT.md) for the firmware requirements and hardware verification checklist. [First Codex task](docs/codex-first-task.md) has a prompt you can paste into the Codex panel.
3. For Arduino IDE development, open [firmware/SMBT/SMBT.ino](firmware/SMBT/SMBT.ino) and select the Seeed XIAO ESP32-C3. The root `platformio.ini` points PlatformIO at the same sketch directory. Use **PlatformIO: Build** or `pio run` from the repository root.

Edit `firmware/SMBT/SMBT.cpp` in VS Code for IntelliSense. Arduino IDE opens `SMBT.ino` and compiles `SMBT.cpp` from the same sketch folder. PlatformIO may still warn when the .ino file is opened in VS Code. Choose **Do not show again** on that notification to suppress it.

The starter boots into idle. At the start of `setup()` it preloads both GPIO output latches LOW and then enables the output drivers. The loop only yields. PWM and ADC settings are recorded for later use. The starter performs no measurements and provides no test controls.

PlatformIO clean build passed for `seeed_xiao_esp32c3` with Espressif 32 platform 8.0.0 and Arduino-ESP32 3.3.12, with no external library dependencies. Arduino IDE and Arduino CLI were unavailable for a separate compile.

## V3 board reference

The pin mapping assumes a Seeed XIAO ESP32-C3 on the **Battery Capacity Tester V3.0 schematic, rev. 1.0 (2024-09-12)**. Use the XIAO aliases in the upstream declarations. The schematic labels D2 and D8 by their alternate functions A2 and SCK. [V3 schematic](https://pcbwayfile.s3.us-west-2.amazonaws.com/web/24/10/14/1505160202318.png) · [Seeed pin map](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/) · [Pinned upstream sketch](https://github.com/opengreenenergy/DIY-Smart-Multipurpose-Battery-Tester/blob/548c824dc739ffb0bbbab12bd81b9630c224d43e/Firmware/Smart_Multipurpose_Battery_Tester.ino)

| Function | Verified configuration |
| --- | --- |
| Charger enable | D2 / GPIO4, active HIGH. Q2 pulls down the gate of high-side P-MOSFET Q1 to power U1. R4 biases Q2 off and R5 pulls Q1's gate toward its source. |
| Discharge load | D8 / GPIO8, active HIGH PWM. Zero counts means off. R12/C12/R13 filter and scale the command to U5, which drives Q3. R14 pulls the gate down. |
| Load PWM | The sketch relies on `analogWrite` defaults, 8 bits and 1 kHz in the checked Arduino-ESP32 core. Upstream duty counts run from 0 to 100 of 255. The associated currents are nominal estimates. |
| Battery ADC | A0 / GPIO2 / ADC1_CH2, 200 kΩ over 100 kΩ divider. |
| Reference ADC | A1 / GPIO3 / ADC1_CH3, LM385-1.2 circuit. The sketch uses 1.227 V as its calibration value. |
| ADC sampling | Raw 12-bit counts and default `ADC_11db` attenuation. The sketch averages 100 samples per channel with a 2 ms delay per read, then scales the battery-to-reference count ratio by 1.227 V and the 3:1 divider ratio. |

### Bench verification pending

- Confirm the fitted PCB revision, resistor population, U1 variant and JP state. The project handoff reports JP open. Verify the PWR switch and each ESP USB / CARRIER USB power path on the actual board.
- With the MCU undriven, verify both paths stay off. Scope D2, charger VIN, D8 and the load gate or current during cold boot, reset, bootloader entry, watchdog reset and power loss, including when one USB supply remains powered. Check for brief conduction before `setup()` and steady-state conduction during idle. GPIO8 and GPIO2 are boot straps. [Seeed boot pin notes](https://wiki.seeedstudio.com/exp32c3_d9_d6_d8/)
- Before using measurements or enabling PWM in a test, verify ADC scaling against known voltages and characterize actual load current on the fitted board.

## Charging and cell compatibility

The firmware specification retains the upstream **4.18 V measured software cutoff** for Charge and the charge phase of Analyze. This can end charging before the charger’s current taper finishes. For a **4.35 V-rated** cell, 4.18 V is below the manufacturer’s full-charge voltage, so Analyze may report less capacity than a test starting from the specified full charge. The stock tester is intended for **4.20 V** cells. Determine the cell’s charge rating from its label or exact model datasheet. A cell’s nominal voltage or a multimeter reading alone cannot establish that rating. [Upstream sketch](https://github.com/opengreenenergy/DIY-Smart-Multipurpose-Battery-Tester/blob/main/Firmware/Smart_Multipurpose_Battery_Tester.ino)

**U1’s exact charger variant is unverified.** The inspected chip is marked `LPS` on the first line and `BBAn3` on the second. The `BB` prefix is consistent with the LP4060B5F marking table, but the first line differs. The firmware sets the **4.18 V** threshold. The fitted chip’s fixed regulation voltage remains unverified. [LP4060 datasheet](https://datasheet.lcsc.com/datasheet/pdf/f74433bdc8ce34162cba77e79e023a5d.pdf?productCode=C517259)

## Source and attribution

Open Green Energy developed the original DIY Smart Multipurpose Battery Tester. The idle starter uses a new startup implementation and retains the upstream board settings and duty table. The firmware follows the upstream CC BY-NC-SA 4.0 terms in [LICENCE](LICENCE). [Open Green Energy upstream](https://github.com/opengreenenergy/DIY-Smart-Multipurpose-Battery-Tester) · [Kagee’s Firmware](https://github.com/Kagee/smbt-firmware)
