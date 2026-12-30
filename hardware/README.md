# SBM-20 Geiger sensor (TLC555 HV, 3.3 V pulse out)

Board 110 x 28 mm, 2 layers, all through-hole. Tube sits in two 6.3 mm fuse clips (J2 = anode/+, J3 = cathode).

## Host connector J1 (top to bottom)
| Pin | Name | Notes |
|---|---|---|
| 1 | VIN | 3.0 - 5.5 V, ~1-2 mA |
| 2 | GND | |
| 3 | OUT | open collector, active-LOW pulse ~100-200 us per count, 10k pull-up to VIO |
| 4 | VIO | 3.3 V from on-board LDO while JP1 is closed. Cut JP1 and feed 1.8-5 V here for other logic levels |

ESP32: VIN->3V3 or 5V, GND, OUT->any GPIO, count FALLING edges (interrupt or PCNT). Leave VIO unconnected.
CPM -> dose (SBM-20, approx.): uSv/h = CPM * 0.0057

## How it works
- U1 TLC555 astable (~70 us on / ~330 us off) drives Q1; L1 flyback is rectified by D2 into C7.
- D3+D4 (2 x 200 V) turn on Q2 at ~400 V, which holds U1 RESET low -> burst regulation.
- R6 4.7M anode resistor; cathode pulse through R7 into Q3 (open-collector OUT).
- D5/C8/R10/Q4 stretch each pulse to ~10 ms for LED D6.

## BOM
| Ref | Value |
|---|---|
| U1 | TLC555CP (DIP-8, CMOS only - not NE555) |
| U2 | MCP1700-3302E/TO |
| Q1 | MPSA44 / KSP44 (400 V, pinout E-B-C) |
| Q2, Q3 | BC547C |
| Q4 | BC557C |
| L1 | 10 mH radial, 5 mm pitch, Isat >= 80 mA (e.g. Bourns RLB0914-103KL) |
| D1, D5 | 1N4148 |
| D2 | UF4007 (or 1N4937) |
| D3, D4 | 200 V zener, DO-41 (BZX85C200 / 1N5388B) |
| D6 | 3 mm red LED (high efficiency) |
| C1 | 47 uF / 10 V electrolytic, 5 mm dia |
| C2, C3 | 1 uF ceramic, 5 mm pitch |
| C4, C5 | 10 nF |
| C6 | 100 nF |
| C7 | 10 nF / 1 kV ceramic disc, 7.5 mm pitch |
| C8 | 22 nF |
| R1 | 6.8k |
| R2 | 47k |
| R3 | 1k |
| R4 | 220k |
| R5, R8 | 100k |
| R6 | 4.7M (>= 350 V rated, e.g. 0.5 W) |
| R7, R9 | 10k |
| R10 | 470k |
| R11 | 330R |
| R12 | 1M |
| J1 | 1x4 pin header 2.54 mm |
| J2, J3 | 6.3 mm (3AG) PCB fuse clip, single-lead (Littelfuse 122 style) |
| Tube | SBM-20 (J305 / M4011 also work at ~400 V) |

## Before ordering
- Check clip spacing (100 mm centre-to-centre) and the clip footprint (single 2.0 mm hole) against your actual tube and clips.
- HV: measure with a >= 1 G-ohm divider/probe; a 10M DMM loads the supply and reads low. Trim by changing D3/D4 (e.g. 180 V + 200 V).
- 400 V is present on the left end of the board (L1, Q1, D2, C7, D3, R6, J2). Conformal-coat or enclose it.
