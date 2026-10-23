# Simulation Contract and Migration Handoff


## 1. Scope
This contract describes what is actually implemented and verified in the current project for migration to another educational web simulator.

It does NOT claim physical thermal validation of lamp/sensor coupling.

## 2. Runtime surfaces and behavior

### 3D breadboard surface
- Authoritative for firmware-driven project wiring: `wiring/wiring.json`.
- Executes Uno firmware and button/LCD interactions in Tinkered's 3D runtime.
- Current scene uses simulation substitutions:
  - LM35 simulated by potentiometer source + resistor/filter network.
  - Lamp simulated by 24ohm + 4.7ohm series hot-load approximation.

### 2D schematic surface
- `schematic/main.sch` is a separate netlist/visualization/analog-solver surface.
- In current model, several registry symbols (LCD/buttons/pot/mosfet) are design-only for analog solver context and do not model full interactive behavior.
- Useful for ERC/spice topology checks, not a replacement for 3D LCD visibility tests.

## 3. Firmware contract

### Board and toolchain
- Board: Arduino Uno (`arduino:avr:uno`)
- Framework: Arduino
- Current compile evidence in this pass:
  - Flash: 20718 / 32256 bytes
  - RAM: 917 / 2048 bytes
- Library dependency: `marcoschwartz/LiquidCrystal_I2C` (PlatformIO id in `platformio.ini`).

### Functional contract
- State machine: IDLE -> HEATING -> HOLDING -> COOLING -> COMPLETE/ERROR
- Editable persisted params: T_SET, t_heating, t_holding, t_cooling, Kp, Ki, Kd
- EEPROM persistence: CRC-protected v2 record + legacy migration fallback
- Buttons: OK, Cancel, Plus, Minus with software debounce
- Disturbance: PRNG (xorshift32) random timing for LOW/Hi-Z shunt on D10 (fixed hardware amplitude)

### Disturbance semantics
- Randomized quantity currently: pulse timing (ON/OFF intervals)
- Disturbance amplitude: fixed by resistor network and source impedance
- If assignment interpretation requires random amplitude levels, this is a known gap and needs hardware redesign (e.g., switched resistor ladder / DAC-like injection), not a software-only claim.

### Safety guards
- Start lock requires both A0 and A1 fresh/valid/in-range and monitor < overtemp
- Runtime faults latch on stale/invalid sensor channels or loop stall
- Heater output forced OFF on cancel/error/complete and during boot diagnostics

## 4. Electrical/model assumptions
- LM35 transfer for simulation interpretation: 10mV/C
- A0 path disturbed; A1 monitor from same simulated source (not independent sensor redundancy)
- Heater model 24+4.7ohm approximates nominal hot lamp resistance (~28.7ohm, ~5.02W @12V)
- No filament inrush model and no thermal plant coupling to sensor in current scene

## 5. Unsupported / not provided by export
- No direct export of reusable component meshes/textures (GLB/glTF) from current library runtime.
- No fabricated mesh files included in this handoff.
- Mechanical safety elements (holder, guard, thermal cutoff placement) are physical engineering tasks, not simulator-verified behavior.

## 6. Required physical parts absent from 3D scene
- Real LM35DZ sensor package behavior
- Real incandescent lamp and holder thermal behavior
- Thermal cutoff device behavior/placement
- Fuse and switch thermal/current trip behavior
- Mechanical mount and touch guard

## 7. Evidence references in project
- `wiring/wiring.json`
- `schematic/main.sch`
- `src/main.cpp`, `src/config.h`, `platformio.ini`
- `docs/deliverables.md`
- `docs/net_table.json`
- `specs/bom.json`
- `docs/steps.json`
