# smbt-firmware

> **Alpha source code only.** The current implementation is limited to idle startup and an OLED placeholder with minimal real hardware testing..

**smbt-firmware** is an independent rewrite of Open Green Energy’s original firmware for the DIY Smart Multipurpose Battery Tester (SMBT) V3 with a Seeed XIAO ESP32-C3. The rewrite aims to make the code easier to maintain by separating board configuration, measurements, test control, the OLED interface, and serial logging.

Open Green Energy sells the [Smart Multipurpose Battery Tester V3 hardware on Tindie](https://www.tindie.com/products/opengreenergy/smart-multipurpose-battery-tester/).

The project will retain Charge, Discharge, Analyze, and Internal Resistance modes. Planned additions include an OLED power checklist for standalone and PC logging, cancellable tests, and USB logging for Arduino Serial Plotter and Serial Studio.

The code is written using whichever GPT version is standard at the time, with humans setting the goals and directing development. GPT stands for Generative Pre-trained Transformer, a family of large language models (LLMs) familiar to many people through ChatGPT.

## Project status

The firmware currently boots into idle with the charger and discharge load commanded off. The OLED shows an idle placeholder with a blinking cursor. Measurements, test modes, OLED menus, and logging are still unimplemented. See [PROJECT.md](PROJECT.md) for the design and verification checklist.

## Build

- **Arduino IDE**. Open [SMBT.ino](firmware/SMBT/SMBT.ino) and select **Seeed XIAO ESP32C3**. Install the OLED library as described in the [Arduino IDE setup](#arduino-ide) below. The IDE compiles [SMBT.cpp](firmware/SMBT/SMBT.cpp) and the other C++ files in the sketch folder.
- **PlatformIO**. In VS Code, use **PlatformIO: Build** from the Command Palette. For command-line builds, run `pio run` from the repository root in the PlatformIO Core CLI. PlatformIO builds the same sources and installs the OLED dependency declared in `platformio.ini`.

PlatformIO built the idle firmware with Espressif 32 platform 8.0.0 and Arduino-ESP32 3.3.12, with Adafruit SSD1306 2.5.17, Adafruit GFX Library 2.0.0, and Adafruit BusIO 1.17.4. A separate Arduino IDE build is pending.

## Flash from source

Remove the test cell, disconnect **CARRIER USB**, and set the tester's **PWR** switch to **OFF**. Connect your computer to **ESP USB**, the connector on the XIAO ESP32-C3 itself, with a USB data cable. Flashing replaces the firmware currently on the XIAO.

![Top view of the Smart Multipurpose Battery Tester V3 PCB. CARRIER USB is on the left edge above the power switch, and ESP USB is on the bottom edge near the left corner.](docs/smbt-v3-ports.png)

Simplified top view based on the [upstream board photo](https://github.com/opengreenenergy/DIY-Smart-Multipurpose-Battery-Tester/blob/548c824dc739ffb0bbbab12bd81b9630c224d43e/Images/PCB.png).

### Arduino IDE

1. Install **esp32 by Espressif Systems** in Boards Manager. If the package is missing, follow the [Seeed Arduino IDE setup guide](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/).
2. In Library Manager, install **Adafruit SSD1306** (2.5.17 or a newer 2.5.x patch). Choose **Install all** when prompted to install its dependencies, **Adafruit GFX Library** and **Adafruit BusIO**. Arduino IDE finds installed libraries when it builds the sketch. [Adafruit library documentation](https://github.com/adafruit/Adafruit_SSD1306)
3. Open [SMBT.ino](firmware/SMBT/SMBT.ino) and select **Seeed XIAO ESP32C3** under **Tools → Board**.
4. Select the XIAO's serial port under **Tools → Port**, then click **Upload**.

### PlatformIO

In VS Code, use **PlatformIO: Upload** from the Command Palette. Run the `pio` commands below in the **PlatformIO Core CLI**. In VS Code, press **Ctrl+Shift+P** (**Cmd+Shift+P** on macOS), type **PlatformIO: Open PlatformIO Core CLI**, and press **Enter**. In the terminal it opens, run this command from the repository root.

```sh
pio run -e seeed_xiao_esp32c3 -t upload
```

If PlatformIO selects the wrong port, run `pio device list` and retry with `--upload-port COM5`, replacing `COM5` with the XIAO's port. [PlatformIO upload options](https://docs.platformio.org/en/latest/core/userguide/cmd_run.html#cmdoption-pio-run-upload-port)

### If the port is missing or upload stalls

Unplug **ESP USB**, hold **BOOT** on the XIAO, reconnect the USB cable, and release **BOOT**. Select the port that appears and retry the upload. If the board stays in download mode after upload, press **RESET** once. The current firmware shows the idle placeholder on the OLED and emits no serial output. [Seeed upload troubleshooting](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/#troubleshooting)

## V3 board reference

The pin mapping assumes a Seeed XIAO ESP32-C3 on the **Battery Capacity Tester V3.0 schematic, rev. 1.0 (2024-09-12)**. The schematic labels D2 and D8 by their alternate functions A2 and SCK. [V3 schematic](https://pcbwayfile.s3.us-west-2.amazonaws.com/web/24/10/14/1505160202318.png) · [Seeed pin map](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/) · [Pinned upstream sketch](https://github.com/opengreenenergy/DIY-Smart-Multipurpose-Battery-Tester/blob/548c824dc739ffb0bbbab12bd81b9630c224d43e/Firmware/Smart_Multipurpose_Battery_Tester.ino)

| Function | Verified configuration |
| --- | --- |
| Charger enable | D2 / GPIO4, active HIGH. Q2 pulls down the gate of high-side P-MOSFET Q1 to power U1. R4 biases Q2 off and R5 pulls Q1's gate toward its source. |
| Discharge load | D8 / GPIO8, active HIGH PWM. Zero counts means off. R12/C12/R13 filter and scale the command to U5, which drives Q3. R14 pulls the gate down. |
| Load PWM | The upstream sketch relies on `analogWrite` defaults, 8 bits and 1 kHz in the checked Arduino-ESP32 core. Upstream duty counts run from 0 to 100 of 255. The associated currents are nominal estimates. |
| Battery ADC | A0 / GPIO2 / ADC1_CH2, 200 kΩ over 100 kΩ divider. |
| Reference ADC | A1 / GPIO3 / ADC1_CH3, LM385-1.2 circuit. The upstream sketch uses 1.227 V as its calibration value. |
| ADC sampling | Raw 12-bit counts and default `ADC_11db` attenuation. The upstream sketch averages 100 samples per channel with a 2 ms delay per read, then scales the battery-to-reference count ratio by 1.227 V and the 3:1 divider ratio. |

### Bench verification pending

- Confirm the fitted PCB revision, resistor population, U1 variant and JP state. JP was reported open on the reference board. Verify the PWR switch and each ESP USB / CARRIER USB power path on the actual board.
- With the MCU undriven, verify both paths stay off. Scope D2, charger VIN, D8 and the load gate or current during cold boot, reset, bootloader entry, watchdog reset and power loss, including when one USB supply remains powered. Check for brief conduction before `setup()` and steady-state conduction during idle. GPIO8 and GPIO2 are boot straps. [Seeed boot pin notes](https://wiki.seeedstudio.com/exp32c3_d9_d6_d8/)
- Before using measurements or enabling PWM in a test, verify ADC scaling against known voltages and characterize actual load current on the fitted board.

## Charging and cell compatibility

The firmware specification retains the upstream **4.18 V measured software cutoff** for Charge and the charge phase of Analyze. This can end charging before the charger’s current taper finishes. For a **4.35 V-rated** cell, 4.18 V is below the manufacturer’s full-charge voltage, so Analyze may report less capacity than a test starting from the specified full charge. The stock tester is intended for **4.20 V** cells. Determine the cell’s charge rating from its label or exact model datasheet. A cell’s nominal voltage or a multimeter reading alone cannot establish that rating. [Upstream sketch](https://github.com/opengreenenergy/DIY-Smart-Multipurpose-Battery-Tester/blob/main/Firmware/Smart_Multipurpose_Battery_Tester.ino)

**U1’s exact charger variant is unverified.** The inspected chip is marked `LPS` on the first line and `BBAn3` on the second. The `BB` prefix is consistent with the LP4060B5F marking table, but the first line differs. The fitted chip’s fixed regulation voltage remains unverified. [LP4060 datasheet](https://datasheet.lcsc.com/datasheet/pdf/f74433bdc8ce34162cba77e79e023a5d.pdf?productCode=C517259)

## Source and attribution

Open Green Energy developed the original DIY Smart Multipurpose Battery Tester. The firmware follows the upstream CC BY-NC-SA 4.0 terms in [LICENCE](LICENCE). [Open Green Energy upstream](https://github.com/opengreenenergy/DIY-Smart-Multipurpose-Battery-Tester)
