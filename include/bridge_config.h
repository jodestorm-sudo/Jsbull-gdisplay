#pragma once
#include <Arduino.h>

// PLACEHOLDER GPIOs ONLY. Change for the exact development board.
// Keep controller/display signals disconnected until voltage and interface
// type have been measured and suitable protection/buffering is installed.
namespace BridgeConfig {
  // USB serial console
  constexpr uint32_t CONSOLE_BAUD = 115200;

  // Candidate UART settings. These are experimental starting values, not
  // verified JSBull or display protocol settings.
  constexpr uint32_t CONTROLLER_BAUD = 9600;
  constexpr uint32_t DISPLAY_BAUD = 9600;

  // ESP32 classic defaults; check pin availability on your exact board.
  constexpr int CONTROLLER_RX_PIN = 16;
  constexpr int DISPLAY_RX_PIN = 4;

  // RX-only capture: no TX pins are assigned in Stage 0.
  constexpr size_t RX_BUFFER_SIZE = 512;
  constexpr uint32_t REPORT_INTERVAL_MS = 100;
  constexpr size_t MAX_BYTES_PER_REPORT = 48;
}
