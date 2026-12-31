#pragma once
#include <Arduino.h>
namespace BridgeConfig {
  constexpr uint32_t CONSOLE_BAUD = 115200;
  // Candidate SW900-family rate. SCWIL Lithium II manual confirms UART,
  // but does not specify baud or framing.
  constexpr uint32_t CONTROLLER_BAUD = 9600;
  constexpr uint32_t DISPLAY_BAUD = 9600;
  // Placeholder GPIOs; verify exact ESP32 board and use protected inputs.
  constexpr int CONTROLLER_RX_PIN = 16; // Controller TX -> display green/RX
  constexpr int DISPLAY_RX_PIN = 4;     // Display yellow/TX -> controller RX
  constexpr size_t RX_BUFFER_SIZE = 512;
  constexpr uint32_t REPORT_INTERVAL_MS = 100;
  constexpr size_t MAX_BYTES_PER_REPORT = 48;
}
