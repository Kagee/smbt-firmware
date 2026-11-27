# Kagee’s Firmware

Arduino C++ firmware starter for the Open Green Energy DIY Smart Multipurpose Battery Tester V3 with a Seeed XIAO ESP32-C3. Planned modes include Charge, Discharge, Analyze, and Internal Resistance, with an OLED interface and USB serial logging.

## Get started

1. Extract the ZIP and open the `smbt-firmware` folder in VS Code. It contains `AGENTS.md` for Codex and extension recommendations for Codex and PlatformIO.
2. Read [PROJECT.md](PROJECT.md) for the firmware requirements and hardware verification checklist. [First Codex task](docs/codex-first-task.md) has a prompt you can paste into the Codex panel.
3. For Arduino IDE development, open [firmware/SMBT/SMBT.ino](firmware/SMBT/SMBT.ino) and select the Seeed XIAO ESP32-C3. The root `platformio.ini` points PlatformIO at the same sketch directory. Once the firmware entry points are implemented, use **PlatformIO: Build** or `pio run` from the repository root.

The sketch and C++ modules are empty placeholders. Add `setup()` and `loop()` when implementing the firmware. Hardware behavior and dashboard integration still need verification.

## Charging and cell compatibility

The firmware specification retains the upstream **4.18 V measured software cutoff** for Charge and the charge phase of Analyze. This can end charging before the charger’s current taper finishes. For a **4.35 V-rated** cell, 4.18 V is below the manufacturer’s full-charge voltage, so Analyze may report less capacity than a test starting from the specified full charge. The stock tester is intended for **4.20 V** cells. Determine the cell’s charge rating from its label or exact model datasheet. A cell’s nominal voltage or a multimeter reading alone cannot establish that rating. [Upstream sketch](https://github.com/opengreenenergy/DIY-Smart-Multipurpose-Battery-Tester/blob/main/Firmware/Smart_Multipurpose_Battery_Tester.ino)

**U1’s exact charger variant is unverified.** The inspected chip is marked `LPS` on the first line and `BBAn3` on the second. The `BB` prefix is consistent with the LP4060B5F marking table, but the first line differs. The firmware sets the **4.18 V** threshold. The fitted chip’s fixed regulation voltage remains unverified. [LP4060 datasheet](https://datasheet.lcsc.com/datasheet/pdf/f74433bdc8ce34162cba77e79e023a5d.pdf?productCode=C517259)

## Source and attribution

Open Green Energy developed the original DIY Smart Multipurpose Battery Tester. Use its sketch and schematic as hardware and behavior references. Preserve applicable notices and verify license terms before incorporating or redistributing upstream code or assets. [Open Green Energy upstream](https://github.com/opengreenenergy/DIY-Smart-Multipurpose-Battery-Tester) · [Kagee’s Firmware](https://github.com/Kagee/smbt-firmware)
