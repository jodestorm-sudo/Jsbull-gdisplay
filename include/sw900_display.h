#pragma once
#include <Arduino.h>

// User's SMP900-VA03 / SW900-VA-family display profile.
// Closest manufacturer manual: SCWIL SW-900VA, Lithium II, V6.03.
// Exact SMP900-VA03 firmware revision is not yet confirmed.
namespace Sw900Display {
  constexpr char MODEL[] = "SMP900-VA03 / SW-900VA family";
  constexpr char MANUAL_MODEL[] = "SCWIL SW-900VA";
  constexpr char PROTOCOL_LABEL[] = "Lithium II";
  constexpr char MANUAL_VERSION[] = "V6.03";
  constexpr uint8_t PIN_RED_VCC = 1;
  constexpr uint8_t PIN_BLUE_K = 2;
  constexpr uint8_t PIN_BLACK_GND = 3;
  constexpr uint8_t PIN_GREEN_DISPLAY_RX = 4; // controller -> display
  constexpr uint8_t PIN_YELLOW_DISPLAY_TX = 5; // display -> controller
  constexpr uint32_t CANDIDATE_BAUD = 9600;
  constexpr size_t CANDIDATE_CONTROLLER_FRAME_LENGTH = 14;
}
