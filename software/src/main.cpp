#include <Arduino.h>
#include <esp_timer.h>

#include "config.h"
#include "rate_window.h"

static HardwareSerial uart(UART_PORT);
static RateWindow window;

static volatile uint32_t pulseCount = 0;

static void IRAM_ATTR onPulse() {
    static int64_t lastPulseUs = -static_cast<int64_t>(DEAD_TIME_US);
    const int64_t now = esp_timer_get_time();
    if (now - lastPulseUs >= DEAD_TIME_US) {
        lastPulseUs = now;
        pulseCount = pulseCount + 1;
    }
}

void setup() {
    uart.begin(UART_BAUD, SERIAL_8N1, UART_RX_PIN, UART_TX_PIN);
    uart.println("time_s,total,cps,cpm,usv_h");

    // The pull-up keeps the input quiet if the Geiger board is disconnected.
    pinMode(PULSE_PIN, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(PULSE_PIN), onPulse, FALLING);
}

void loop() {
    static uint32_t lastSampleMs = millis();
    static uint32_t lastTotal = 0;
    static uint32_t seconds = 0;

    if (millis() - lastSampleMs < 1000) {
        delay(1);
        return;
    }
    lastSampleMs += 1000;
    ++seconds;

    const uint32_t total = pulseCount;
    const uint32_t cps = total - lastTotal;
    lastTotal = total;
    window.add(cps);

    const float cpm = window.cpm(DEAD_TIME_US);
    uart.printf("%lu,%lu,%lu,%.1f,%.3f\n",
                static_cast<unsigned long>(seconds),
                static_cast<unsigned long>(total),
                static_cast<unsigned long>(cps),
                cpm, cpm * USV_PER_HOUR_PER_CPM);
}
