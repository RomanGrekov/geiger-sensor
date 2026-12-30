#pragma once

#include <stdint.h>

// Geiger board J1 pin 3 (OUT): active-LOW pulse, pulled up to 3.3 V on the board.
constexpr int PULSE_PIN = 27;

// Edges closer than this to the last counted pulse are ignored. It must be
// longer than the OUT pulse (~100-200 us), so a noisy rising edge is not counted.
constexpr uint32_t DEAD_TIME_US = 250;

// UART0 is wired to the USB-serial chip on most ESP32 dev boards.
constexpr int UART_PORT = 0;
constexpr int UART_RX_PIN = 3;
constexpr int UART_TX_PIN = 1;
constexpr uint32_t UART_BAUD = 115200;

// Approximate SBM-20 conversion: uSv/h = CPM * factor.
constexpr float USV_PER_HOUR_PER_CPM = 0.0057f;
