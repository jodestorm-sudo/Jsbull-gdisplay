#include <Arduino.h>
#include "bridge_config.h"

HardwareSerial ControllerPort(2);
HardwareSerial DisplayPort(1);

struct CaptureStats {
  uint32_t bytes = 0;
  uint32_t frames = 0;
};

static CaptureStats controllerStats;
static CaptureStats displayStats;
static uint32_t lastReport = 0;

static void printHex(const uint8_t *data, size_t length) {
  for (size_t i = 0; i < length; ++i) {
    if (data[i] < 0x10) Serial.print('0');
    Serial.print(data[i], HEX);
    if (i + 1 < length) Serial.print(' ');
  }
}

static void capturePort(HardwareSerial &port, const char *name,
                        CaptureStats &stats) {
  uint8_t buffer[BridgeConfig::MAX_BYTES_PER_REPORT];
  size_t count = 0;

  while (port.available() && count < sizeof(buffer)) {
    const int value = port.read();
    if (value < 0) break;
    buffer[count++] = static_cast<uint8_t>(value);
  }

  if (count == 0) return;

  stats.bytes += count;
  stats.frames++;

  Serial.print('[');
  Serial.print(millis());
  Serial.print(" ms] ");
  Serial.print(name);
  Serial.print(" bytes=");
  Serial.print(count);
  Serial.print(" data=");
  printHex(buffer, count);
  Serial.println();
}

void setup() {
  Serial.begin(BridgeConfig::CONSOLE_BAUD);
  delay(250);

  Serial.println();
  Serial.println(F("JSBull GDisplay Bridge - Stage 0 passive capture"));
  Serial.println(F("TX DISABLED: firmware will not transmit to either device."));
  Serial.println(F("GPIO and baud settings are placeholders; verify before wiring."));

  // RX-only: TX pin is -1. Do not add TX until the electrical layer and
  // application protocol have been captured and documented.
  ControllerPort.begin(BridgeConfig::CONTROLLER_BAUD, SERIAL_8N1,
                       BridgeConfig::CONTROLLER_RX_PIN, -1);
  DisplayPort.begin(BridgeConfig::DISPLAY_BAUD, SERIAL_8N1,
                    BridgeConfig::DISPLAY_RX_PIN, -1);

  Serial.print(F("Controller capture: RX GPIO "));
  Serial.print(BridgeConfig::CONTROLLER_RX_PIN);
  Serial.print(F(", baud "));
  Serial.println(BridgeConfig::CONTROLLER_BAUD);

  Serial.print(F("Display capture: RX GPIO "));
  Serial.print(BridgeConfig::DISPLAY_RX_PIN);
  Serial.print(F(", baud "));
  Serial.println(BridgeConfig::DISPLAY_BAUD);
}

void loop() {
  capturePort(ControllerPort, "CTRL_RX", controllerStats);
  capturePort(DisplayPort, "DISPLAY_RX", displayStats);

  const uint32_t now = millis();
  if (now - lastReport >= BridgeConfig::REPORT_INTERVAL_MS) {
    lastReport = now;
    // Stats are intentionally low-noise; raw records above contain bytes.
  }

  delay(1);
}
