#include <SPI.h>
#include <mcp_can.h>

#define CAN_CS 10   // Chip Select pin for MCP2515

MCP_CAN CAN(CAN_CS);

void setup() {
  Serial.begin(115200);
  while (!Serial);

  Serial.println("Arduino UNO MCP2515 CAN TX Node");

  // Ensure CS is high before SPI init
  pinMode(CAN_CS, OUTPUT);
  digitalWrite(CAN_CS, HIGH);

  SPI.begin();

  // Initialize MCP2515 @ 500 kbps with 8 MHz crystal
  if (CAN.begin(MCP_ANY, CAN_500KBPS, MCP_8MHZ) == CAN_OK) {
    Serial.println("MCP2515 Init OK");
  } else {
    Serial.println("MCP2515 Init FAIL");
    while (1);
  }

  CAN.setMode(MCP_NORMAL);
  Serial.println("CAN Mode: NORMAL");
}

void loop() {
  byte data[1] = {0xAA};

  byte status = CAN.sendMsgBuf(0x123, 0, 1, data);

  if (status == CAN_OK) {
    Serial.println("TX OK");
  } else {
    Serial.print("TX FAIL, error = ");
    Serial.println(status);
  }

  delay(1000);
}

