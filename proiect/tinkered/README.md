# Arduino Uno PID Temperature Control (Repaired)

Historical simulation export from October 2026. The component selection has since been revised; see the [progress update of 16 November](../progres/2026-11-16.md). This export has not been regenerated for that selection. The source and verification results below describe this earlier prototype.

This project implements a 3-phase PID temperature controller for Arduino Uno with:
- 16x2 I2C LCD + 4 buttons (`OK`, `Cancel`, `+`, `-`)
- PID control with elapsed-time integral/derivative handling
- EEPROM persistence with version + CRC + migration from legacy record
- Electrical disturbance injection on the measurement path using D10 in LOW/Hi-Z mode and PRNG timing
- Separate 12 V heater power loop switched by one IRLZ44N low-side MOSFET

## October simulation model vs physical target

Physical target:
- LM35DZ temperature sensor
- One 12 V / 5 W incandescent W5W/T10 bulb and holder
- Uno powered from USB
- Heater powered from separate 12 V source

Simulation substitutes used:
- LM35DZ substitute: `potentiometer-10000` as manual analog source (`LM35SIG`), routed through `2.2k` isolation to A0 and A1.
- Bulb substitute: `24 ohm + 4.7 ohm` series load (~28.7 ohm nominal hot resistance).

Calculated hot-load equivalent at 12 V:
- I ≈ 0.418 A
- P ≈ 5.02 W

Important: this constant resistor pair models only nominal hot electrical behavior. Incandescent cold inrush and thermal resistance variation are not modeled.

## Pin map

- `A0`: disturbed control measurement path (LM35 substitute + D10 shunt chain)
- `A1`: undisturbed monitoring/safety measurement path
- `A4/SDA`: LCD SDA
- `A5/SCL`: LCD SCL
- `D2`: OK button
- `D3`: Cancel button
- `D4`: Plus button
- `D5`: Minus button
- `D9`: heater PWM to MOSFET gate via 220 ohm
- `D10`: disturbance shunt control (OUTPUT LOW active, INPUT Hi-Z inactive)

## Disturbance network (electrical)

Implemented in wiring:
- `D10 -> 10k -> 10k -> 10k -> 10k -> 10k -> A0` (50k total)
- Sensor branch: `LM35SIG -> 2.2k -> A0`
- Monitor branch: `LM35SIG -> 2.2k -> A1`
- Bias/detect resistor: `LM35SIG -> 10k -> GND`
- Filters: `A0 -> 100nF -> GND`, `A1 -> 100nF -> GND`
- Decoupling: `5V -> 100nF -> GND`

Firmware behavior:
- Disturbance OFF: D10 is released (Hi-Z, no driven LOW/HIGH)
- Disturbance ON: PRNG scheduler alternates shunt connected (D10 LOW) and released (Hi-Z)
- Never drives D10 HIGH, never uses INPUT_PULLUP on D10

Reference calculations used for documentation:
- With ideal 0.5 V source and shunt ON (2.2k source path, 50k shunt): A0 ≈ 0.479 V (~2.1 C lower apparent reading).
- With higher source impedance example (7.2k + 50k divider): A0 ≈ 0.437 V (~6.3 C lower apparent reading).
- Shunt current at 0.5 V through 50k: ~10 uA.

## Firmware behavior summary

State machine:
- `IDLE -> HEATING -> HOLDING -> COOLING -> COMPLETE`
- `ERROR` latch on invalid/stale sensor, overtemperature, heat endpoint failure, hold instability, or cool endpoint failure.

Safety policy (didactic conservative defaults):
- Setpoint bounds: 30..60 C
- Valid sensor range: 5..100 C
- Overtemperature trip: 75 C (from monitor path A1)
- Start requires fresh valid measurement
- Stale/invalid during run forces heater OFF and latches fault

Phase checks:
- HEATING endpoint requires symmetric tolerance around setpoint (+/-2 C)
- HOLDING fails on sustained error >3 C for >=15 s
- COOLING uses decreasing target trajectory toward ambient+5 C (bounded), with endpoint validation at timeout

UI:
- LCD shows current temp, target, phase, disturbance status, and phase remaining time
- Secondary LCD page shows monitor temperature and PWM

## Build configuration

- Board: `arduino:avr:uno`
- PlatformIO environment: `uno`
- Framework: Arduino
- LCD library: `marcoschwartz/LiquidCrystal_I2C` (registry version 1.1.4)

## Current verification — independent correction14 October2026

See docs/deliverables.md. The live schematic is corrected and persisted:0 ERC errors/2 I2C model advisories, including after tab reopening and browser refresh. All70 connected terminals match21 conductive nets in wiring.json. Firmware and3D wiring were preserved. Independent Uno build20,080flash/905staticRAM;8/8 host mocked-I/O checks; actual3D LCD startup PID ready text observed. Full phase/menu/EEPROM/fault runtime matrix and physical thermal assembly remain NOT TESTED. No new SPICE solve was claimed in this correction.

The source uses a single50k D10 shunt with random timing. The separate researched physical module/two-shunt design is a proposed next revision, not installed here. A1 shares the same sensor and is not independent hardware redundancy. Potentiometer source impedance can make A1 change during shunt switching in this substitute scene.

Keep lamp power off the breadboard in the real build; use appropriate DC fuse/holder/switch/cutoff/mounting. A physical DFR0457 module has different wiring from the bare low-side IRLZ44N shown here. USB powers the Uno. Physical verification and complete purchase qualification are still pending.
