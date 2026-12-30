# SBM-20 Geiger counter

A small Geiger counter that you can connect to any microcontroller. The board
turns a 3.0–5.5 V supply into the ~400 V that an SBM-20 Geiger–Müller tube needs.
It converts every particle the tube detects into a clean 3.3 V logic pulse.
An ESP32 counts the pulses and reports counts per minute and an approximate dose
rate over UART.

![Geiger sensor board](hardware/images/pcb-3d-iso.png)

## Main idea

- **One small board, one 4-pin connector.** J1 carries VIN, GND, OUT and VIO, so
  the sensor connects to a host with four wires and needs no setup.
- **Simple, low-power high voltage.** A TLC555 drives a small boost converter
  (L1, Q1, D2) that charges C7 to ~400 V. Two 200 V zeners (D3, D4) and Q2 stop the
  555 when the voltage is reached, so the supply runs in short bursts and the
  whole board draws only ~1–2 mA.
- **Logic-friendly output.** Each count pulls the cathode up for a moment. Q3
  turns that into an active-LOW open-collector pulse (~100–200 µs) on OUT, pulled up
  to VIO. VIO is 3.3 V from the on-board regulator. Cut JP1 to use another logic level.
- **Visible feedback.** The LED D6 flashes for ~10 ms on every count.
- **All through-hole**, 110 × 28 mm, 2 layers, easy to hand-solder. The tube sits
  in two 6.3 mm fuse clips. J305 and M4011 tubes work too.

| Folder | Contents |
|---|---|
| [hardware/](hardware/README.md) | KiCad project: schematic, PCB, BOM, connector pinout, rendered images |
| [software/](software/README.md) | ESP32 firmware (PlatformIO): counts pulses, prints `time_s,total,cps,cpm,usv_h` once a second |

## Pictures

| Top | Bottom |
|---|---|
| ![Top](hardware/images/pcb-3d-top.png) | ![Bottom](hardware/images/pcb-3d-bottom.png) |

PCB layout (copper and silkscreen): [top](hardware/images/pcb-layout-top.png), [bottom](hardware/images/pcb-layout-bottom.png)

### Schematic

![Schematic](hardware/images/schematic.png)

## Testing the board after assembly

> **Warning: high voltage.** The left end of the board (L1, Q1, D2, C7, D3, R6 and
> the J2 clip) carries ~400 V while powered and for a while after. The current is
> low, but a shock still hurts and can make you drop things. Work with one hand.
> Discharge C7 before you touch that area: hold a 1–10 MΩ resistor across C7 for
> a few seconds. Don't short it directly.

You need a multimeter and a 3.3 V or 5 V supply. A bench supply with a current
limit is best; set it to ~20 mA. To check the high voltage you also need a
high-voltage probe of ≥ 1 GΩ, or a 100 MΩ resistor (see step 4). An oscilloscope
helps but is optional.

### 1. Visual check (no power, no tube)

- Check the polarity of C1, D1–D6, the orientation of U1 and the transistors, and
  the pinout of Q1 (MPSA44: E-B-C). Make sure U1 is a **TLC555**, not an NE555.
- Make sure the zeners D3 and D4 face the way shown on the silkscreen.
  If they are reversed, the high voltage is not limited.
- Measure the resistance between J1 VIN (pin 1) and GND (pin 2). It must not be a
  short. It starts low and rises while C1 charges.

### 2. Supply and logic (no tube)

Connect VIN and GND, and leave the tube out.

| Measure | Expected |
|---|---|
| Supply current | ~1–2 mA after a moment. Tens of mA means a fault: switch off and check Q1, L1, D2, U1 |
| U2 output, VIO (J1 pin 4) | 3.3 V (with JP1 closed) |
| OUT (J1 pin 3) | ≈ VIO, i.e. high, no pulses |
| LED D6 | off |

### 3. Pulse path (no tube, no high voltage needed)

You can test the detector and the LED without the tube. Power the board. Through
a 1–10 kΩ resistor, briefly touch the **J3 (cathode, −) clip** to **VIN**. This
does what a tube discharge does: Q3 switches on, OUT goes LOW while you hold it,
and D6 lights (it stays on ~10 ms after you let go). Do not touch J2: it carries the high voltage.

### 4. High voltage (no tube)

An ordinary 10 MΩ multimeter loads the supply and reads far too low, so measure
in one of these ways:

- With a high-voltage probe (≥ 1 GΩ), between C7 (+) and GND.
- With a **100 MΩ resistor in series** with the meter's + lead (on the 1000 V DC
  range, 10 MΩ input). The real voltage is about the reading × 11. Expect a
  reading of ~36 V, which means ~400 V.

Expect **380–420 V**. If the voltage is too high or too low, change D3 or D4 for
another value, for example 180 V + 200 V. Switch off and discharge C7 before you
continue.

If you have a scope, look at U1 pin 3. You should see bursts of ~2.4 kHz pulses
that stop while the high voltage is at its set point.

### 5. With the tube

Switch off and discharge C7. Insert the SBM-20 with its **anode (+) in J2** (the
"+ 400V" end) and its **cathode (−) in J3**. The + end is marked on the tube.
Switch on again.

- D6 should flash at random every few seconds. In normal background that is
  **~15–35 counts per minute** for an SBM-20 (≈ 0.1–0.2 µSv/h).
- On a scope, OUT shows active-LOW pulses ~100–200 µs long.
- If there are no counts, check the tube polarity and the high voltage. If the
  board counts constantly or in bursts, the high voltage is probably too high.

### 6. With the ESP32

Flash the firmware (see [software/README.md](software/README.md)) and connect
VIN → 3V3 or 5V, GND → GND, OUT → GPIO27, and leave VIO unconnected. Open the
serial monitor at 115200 baud:

```
time_s,total,cps,cpm,usv_h
1,0,0,0.0,0.000
2,1,1,30.0,0.171
```

`total` should go up by one each time D6 flashes. After the first minute, `cpm`
should settle in the background range from step 5.
