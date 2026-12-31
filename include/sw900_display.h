#pragma once
#include <Arduino.h>

// Physical rear label supplied by the user:
// Model: SW900-VA03
// Serial: 250707ESK002D
//
// Closest matching manufacturer manual: SCWIL SW-900VA, Lithium II, V6.03.
// The exact packet-level firmware variant is not established by the label.
namespace Sw900Display {
  constexpr char MODEL[] = "SW900-VA03";
  constexpr char SERIAL[] = "250707ESK002D";
  constexpr char FAMILY[] = "SW900-VA";
  constexpr char MANUAL_MODEL[] = "SCWIL SW-900VA";
  constexpr char PROTOCOL_LABEL[] = "Lithium II (family/manual match; not packet-verified)";
  constexpr char MANUAL_VERSION[] = "V6.03";
  constexpr uint8_t PIN_RED_VCC = 1;
  constexpr uint8_t PIN_BLUE_K = 2;
  constexpr uint8_t PIN_BLACK_GND = 3;
  constexpr uint8_t PIN_GREEN_DISPLAY_RX = 4; // controller -> display
  constexpr uint8_t PIN_YELLOW_DISPLAY_TX = 5; // display -> controller
  constexpr uint32_t CANDIDATE_BAUD = 9600;
  constexpr size_t CANDIDATE_CONTROLLER_FRAME_LENGTH = 14;
}
