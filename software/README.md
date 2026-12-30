# ESP32 firmware for the Geiger sensor

PlatformIO project (Arduino framework, classic ESP32 dev board). It counts pulses
from the Geiger board and sends one CSV line per second over the ESP32's built-in UART.

## Wiring
| Geiger J1 | ESP32 |
|---|---|
| 1 VIN | 3V3 or 5V |
| 2 GND | GND |
| 3 OUT | GPIO27 |
| 4 VIO | leave unconnected (JP1 closed) |

## UART output
UART0, 115200 baud, 8N1, TX = GPIO1. On most dev boards this is also the USB serial port.

```
time_s,total,cps,cpm,usv_h
1,0,0,0.0,0.000
2,1,1,30.0,0.171
```

| Field | Meaning |
|---|---|
| time_s | seconds since start |
| total | pulses since start |
| cps | pulses in the last second |
| cpm | counts per minute over the last 60 s, corrected for dead time |
| usv_h | approximate dose rate, uSv/h (SBM-20: CPM * 0.0057) |

For the first 60 s `cpm` is extrapolated from the data so far, so it jumps around.
The ESP32 boot log also appears on UART0 before the CSV header. To avoid it, or to
feed another device, use UART2: set `UART_PORT`, `UART_RX_PIN` and `UART_TX_PIN`
in `include/config.h` (for example 2, 16, 17).

## Build and flash
```
pio run                 # build
pio run -t upload       # flash
pio device monitor      # show the output
```
