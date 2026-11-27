# SMBT firmware project brief

Develop smbt-firmware as an independent firmware rewrite for the Open Green Energy DIY Smart Multipurpose Battery Tester V3 using the Seeed XIAO ESP32-C3 and Arduino C++. Arduino IDE is the primary build and upload workflow to maintain compatibility with the Arduino setup used by the original firmware. VS Code and PlatformIO use the same Arduino sources.

Use the upstream sketch and schematic to verify pin assignments, polarity, ADC configuration, and behavior. Preserve attribution and applicable license notices. A clean implementation is acceptable. [Upstream project](https://github.com/opengreenenergy/DIY-Smart-Multipurpose-Battery-Tester) · [smbt-firmware](https://github.com/Kagee/smbt-firmware)

## Source layout

Keep the entry sketch small. Each C++ module can gain a matching header as its interface takes shape.

| File under `firmware/SMBT/` | Responsibility |
| --- | --- |
| `SMBT.ino` | Sketch file that Arduino IDE opens |
| `SMBT.cpp` | Arduino entry points and module coordination |
| `BoardConfig.h` | Verified board pins, polarities, ADC settings, PWM settings, and build-time options |
| `TestController.cpp` | Preflight, test state transitions, timeouts, output control, and shutdown |
| `Measurements.cpp` | Voltage sampling, capacity integration, and resistance calculations |
| `OledMenu.cpp` | Startup checklist, menus, running and result screens, About views |
| `Buttons.cpp` | Button sampling and menu input |
| `SerialTelemetry.cpp` | Arduino Serial Plotter and Serial Studio output |

## Startup and power checklist

Initialize the charger and discharge load to **OFF** immediately on boot. After any watchdog acknowledgement required below, show **Select usage mode:** with **PC logging** and **Standalone**.

| Screen | Numbered checklist |
| --- | --- |
| **PC logging checklist:** | 1. PC: ESP USB<br>2. Power: CARRIER USB<br>3. PWR switch **OFF** |
| **Standalone checklist:** | 1. ESP USB unplugged<br>2. Power: CARRIER USB<br>3. PWR switch **ON** |

Use the small OLED font and a colon after each checklist title. Use the compact case icons for the connectors, labeled **ESP USB** and **CARRIER USB**, with no arrows. Use tight margins so **ESP USB unplugged** fits on a single line. Provide **Confirmed** and the explicit override **Proceed at my own risk**. Either choice enters the menu. Energizing an output requires a later explicit **Start** and successful preflight.

The intended PC logging setup uses **PWR OFF**, the PC connected to **ESP USB**, and a separate supply connected to the case connector with the power/lightning symbol (**CARRIER USB**). The intended standalone setup uses **ESP USB** unplugged, power on **CARRIER USB**, and **PWR ON**. **JP is open by default on the board discussed in the handoff.** Verify the power paths and switch behavior on the actual PCB revision before documenting these as validated instructions. Treat checklist confirmation as user input until hardware sensing is verified.

## OLED navigation

- **Test**
  - **Charge** → Start / Cancel
  - **Discharge** → select current and cutoff → Start / Cancel
  - **Analyze** → Start / Cancel
  - **Internal Resistance** → Start / Cancel
  - **Running** → live readings and phase where applicable → Cancel
  - **Result** → final readings and outcome → Start new test / Cancel
- **Settings**
  - **Serial output** → Arduino Serial Plotter / Serial Studio → Back
  - **On new test** → show **`.ssproj only`** → Keep plots / Clear plots / Reset dashboard → Back
- **About**
  - **Tindie** → QR Code / Visible link → Back
  - **Official Firmware** → QR Code / Visible link → Back
  - **smbt-firmware** → QR Code / Visible link → Back

**Start new test** returns to **Ready** and requires a fresh **Start** and fresh battery checks. **Cancel** from Result returns to the test menu.

Encode `HTTPS://GITHUB.COM/KAGEE/SMBT-FIRMWARE` in the smbt-firmware QR and display `https://github.com/kagee/smbt-firmware` in the link view. Use real QR codes with low error correction and a quiet zone. Verify scanning on the physical OLED. Keep the words **QR Code** and **Visible link** in the menu only.

## Test behavior

| Mode | Required behavior |
| --- | --- |
| Preflight | With both outputs off, measure resting cell voltage using the upstream ADC configuration. Flag unusually low or high readings and offer Cancel. Prompt for inspection for swelling, leakage, damage, or unusual heat. Charge and Analyze have a hard 2.5 V minimum. A warning acknowledgement cannot bypass a hard limit. |
| Charge | End when the ESP measures the upstream 4.18 V software cutoff. |
| Discharge | Let the user select current and a 2.8–3.2 V discharge cutoff, preserving upstream standalone cutoff selection. |
| Analyze | Charge to the same 4.18 V cutoff, rest for three minutes with both outputs off, then discharge to the fixed upstream 3.0 V cutoff. Record the active phase and termination reason so a cancelled or interrupted run cannot appear complete. |
| Internal Resistance | Preserve the upstream load step. Calculate resistance from unloaded and loaded voltage and the load current. Label the result an estimate when it uses nominal current. |

Start from the upstream **8-bit PWM table**, with explicit resolution and duty-cycle counts. The associated currents are nominal and vary with voltage, temperature, and board. Label estimated current and capacity accordingly in the OLED results and telemetry.

## Shutdown, timing, and restart

- Use one shutdown routine for normal completion, Cancel, timeout, and faults. Disable the charger and force the discharge load off before the OLED update, telemetry, or buzzer.
- On completion, stay in **Result** with both outputs off and final readings visible. Start a new run only through **Ready**, an explicit **Start**, and fresh preflight.
- Boot into **Idle** with both outputs off after power-up or reset. Configure the watchdog to reset the MCU if the test-control loop hangs. For an identifiable watchdog reset, show **Watchdog reset**, **Potential software/hardware error**, and **Outputs OFF** until acknowledged. Then show the usual usage-mode menu and require a fresh **Start**.
- Use unsigned `millis()` subtraction for elapsed-time checks, including across the roughly 49.7-day rollover.
- Verify both outputs default to off when the MCU is undriven. Look for brief pulses during boot, reset, and power loss on the actual PCB revision.

## Serial logging

**Arduino Serial Plotter** uses plain text, one newline-terminated sample at a time, with stable numeric series labels. Keep debug text and Serial Studio frames out of the stream.

**Serial Studio** should work with the device declaration alone. Send it at boot and again before the first data frame of each test. A PC may power the ESP before Serial Studio opens the port, so the test-start resend covers a missed boot declaration. The user should open Serial Studio before pressing **Start**.

Use a stable schema with test ID, test type, phase, elapsed time, and run state as appropriate. Include validity flags and have the host use them to avoid plotting placeholders. Emit explicit test-start and terminal events. Include test ID in ordinary samples so it survives CSV export across multiple runs.

Ship a portable `.ssproj` once verified. Avoid saving a machine-specific port where the format permits it. Verify import and local port selection on a clean Windows or Linux installation. In the project parser, handle each new test-start event once per test ID and apply the device’s **On new test** preference.

| Preference | Expected project behavior |
| --- | --- |
| Keep plots | Continue without a plot or dashboard reset. |
| Clear plots | Clear plot history through the supported project parser hook. |
| Reset dashboard | Invoke the supported dashboard reset hook. With CSV recording enabled, confirm rotation creates a new file, preserves the previous one, and records the test ID in the new file. |

Before publishing, verify parser hook names, event ordering, supported Serial Studio versions, and CSV behavior. Keep the device-declaration workflow independent of the optional project.

## Verification before release

- Build from both Arduino IDE and PlatformIO and record the core, platform, and dependency versions used.
- Confirm pin aliases, polarity, ADC setup, power paths, and default-off behavior on the actual revision. Measure outputs during boot, reset, power loss, and watchdog recovery.
- Verify that Cancel, completion, timeout, and faults switch outputs off before any user-facing activity. Exercise hard limits, a cancelled Analyze, a fresh start from Result, and elapsed-time rollover.
- Check OLED fit and scan every QR code on the actual screen.
- Check Plotter samples and Serial Studio declaration recovery, validity flags, test IDs, terminal events, project hooks, and CSV rotation.

## Later work

- **Optional, untested `CHRG` modification.** First verify U1 and its regulation voltage. The idea is to remove the charger-status LED, connect its `CHRG`-side pad to XIAO **D10** after verifying the assignment, and add an approximately **10 kΩ** pull-up to verified **3.3 V**. The OLED supply pad is a candidate after checking voltage and access. Both charge completion and charger-input dropout can appear HIGH with that pull-up. Bench-test how to distinguish those states before letting this signal advance Analyze into discharge. Any future support belongs in build-time board configuration. The starter release keeps the upstream cutoff and has no 4.35 V charging menu.
- **Measured discharge-current table.** Characterize PWM current over battery voltage and operating temperature across boards. Publish a nominal reference only if results agree closely enough. Treat a single board’s measurements as its own calibration.
- **PWR switch sensing.** Investigate whether a simple modification can reliably detect the state and flag a mode mismatch. Verify which power-path conditions the signal actually proves.
