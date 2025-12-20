#include <SPI.h>
#include <mcp2515.h>

#define CS_PIN 5   // GPIO5 = D1 on NodeMCU  ✅ FIXED

MCP2515 mcp2515(CS_PIN);
struct can_frame canMsg;

void setup() {
  Serial.begin(115200);
  delay(1000);

  SPI.begin();
  SPI.setFrequency(1000000); // 1 MHz (safe)

  mcp2515.reset();
  mcp2515.setBitrate(CAN_500KBPS, MCP_8MHZ); // ✅ MATCH TX

  if (mcp2515.setNormalMode() == MCP2515::ERROR_OK) {
    Serial.println("MCP2515 RX Ready (Normal Mode)");
  } else {
    Serial.println("MCP2515 Init Failed!");
    while (1);
  }
}

void loop() {
  if (mcp2515.readMessage(&canMsg) == MCP2515::ERROR_OK) {
    Serial.print("RX ID: 0x");
    Serial.print(canMsg.can_id, HEX);
    Serial.print(" Data: ");
    for (int i = 0; i < canMsg.can_dlc; i++) {
      if (canMsg.data[i] < 0x10) Serial.print("0");
      Serial.print(canMsg.data[i], HEX);
      Serial.print(" ");
    }
    Serial.println();
  }
}
