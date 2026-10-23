# Independent schematic correction — 14 October 2026

The live Tinkered project was repaired directly.

## Cause

The generated manual main.sch did not retain the breadboard synchronization data. Studio added its automatic circuit while preserving legacy wires/labels and two unmatched symbols: catalog Arduino A1 and explicit voltage source V1. The live saved file consequently contained26 symbols, including a second registry Arduino and a second12V source. This was confirmed from the saved backend file, not only from the screen.

## Correction

Reconstructed individual conductive nodes from wiring.json. Rebuilt one24-symbol schematic with a separated layout and short labelled connections. Retained the actual scene component IDs and breadboardSync data, including the current wiring source hash and the exact tracked symbol/wire/label IDs. Removed the obsolete mixed wire graph, catalog Arduino and duplicate source. Firmware and3D wiring were preserved byte-for-byte.

Independent geometry/net-label comparison covers70 connected terminals and21 conductive nets, including button fixed-contact pairs and Arduino header aliases. The corrected schematic matches the3D net partition with no extra merges or opens. The full Studio count also includes unused isolated pins, so its41-net total differs from the21 connected nets in this comparison.

## Executed verification

- Static conductor comparison: PASS,70 terminals /21 connected nets.
- Fresh backend readback:24 symbols, legacy duplicates absent.
- Immediate displayed ERC:0 errors,2 warnings,16 suggestions.
- Leave Schematic and reopen:ERC OK,24 symbols.
- Full browser refresh, then inspect displayed Rules:0 errors,2 warnings,16 suggestions.
- Source comparison after refresh: firmware andwiring unchanged.

The two remaining warnings concern explicit I2C pull-ups. The selected Tinkered LCD registry declares built-in pull-ups; its module internals are absent from the2D drawing. These are model advisories for this scene, not a reason to connect12V to GPIO or indiscriminately add duplicate physical resistors. Check pull-ups/address/mapping on the actual purchased LCD. The separate top-level3D warning badge may still show expected shared-net/off-MCU-heater advisories; it is not the schematic ERC error count.

Earlier evidence remains valid: independent Uno-target build20,080 flash bytes /905 static RAM bytes,8/8 host mocked-I/O tests,36 exported3D static checks, visible actual3D LCD startup text PID ready and diagnostic completion. This correction did not perform a new SPICE solve or a full interactive control-cycle test. No physical assembly was tested; heating/cooling performance and protection coordination remain unverified.

## Future edits

Preserve breadboardSync and the existing component IDs when editing the saved schematic. Do not replace it with a second independent catalog-based graph while expecting automatic3D synchronization to remove that graph. New3D wiring changes can legitimately regenerate the tracked diagram; recheck the net partition and displayed ERC after reopening. No further Tinkered repair prompt is required for the resolved duplicate-graph issue.

The physical purchasing baseline in the accompanying report uses DFR0457 rather than this simulation's bareIRLZ44N. These power-stage topologies must not be mixed. The proposed two-resistor D10/D11 disturbance revision is still a calculated next revision, not installed firmware. Physical procurement/thermal qualification gaps remain explicit.
