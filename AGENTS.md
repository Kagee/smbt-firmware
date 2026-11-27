# Codex instructions

Read [PROJECT.md](PROJECT.md) before changing firmware behavior. It defines the intended behavior, output shutdown order, and bench checks. Keep [README.md](README.md) accurate about the project status and board limitations.

- Keep Arduino IDE support. Place the Arduino entry point and its C++ modules under `firmware/SMBT/` and use those same sources from PlatformIO. Keep hardware setup in `BoardConfig.h` and the sketch focused on setup and coordination.
- Verify pin aliases, polarity, ADC settings, and PWM behavior against the upstream sketch and schematic. Record source references and identify board-specific details that still need bench verification. Preserve applicable upstream notices if you reuse material.
- Keep charger and load off at startup and on every terminal path. Route completion, cancellation, timeout, and faults through one shutdown routine that disables outputs before OLED, telemetry, or buzzer work. Keep test transitions responsive to cancellation and use rollover-safe elapsed-time calculations.
- Keep the 2.5 V charging minimum and 4.18 V measured cutoff explicit. Keep the optional charger-status and switch-sensing modifications in the backlog.
- Label nominal-current estimates and keep the two serial formats independent. Verify Serial Studio hooks with the target version before committing a finished .ssproj.
- Run available checks for the changed paths. Separate build results from hardware findings and record untested items accurately.
- Whenever you have to analyse files (like schematics etc.), store a local copy of them in <project root>/tmp so you do not have to download them again. Check this folder before asking to download external resources for analysis.
