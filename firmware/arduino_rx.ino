#include <SPI.h>
#include <mcp_can.h>

#define CAN_CS 10

MCP_CAN CAN(CAN_CS);

void setup() {
  Serial.begin(115200);
  while (!Serial);

  Serial.println("Arduino UNO MCP2515 CAN RX Node");

  pinMode(CAN_CS, OUTPUT);
  digitalWrite(CAN_CS, HIGH);

  SPI.begin();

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
  if (!digitalRead(2)) { // Optional INT pin usage
    long unsigned int rxId;
    unsigned char len = 0;
    unsigned char buf[8];

    CAN.readMsgBuf(&rxId, &len, buf);

    Serial.print("RX ID: 0x");
    Serial.print(rxId, HEX);
    Serial.print(" Data: ");

    for (int i = 0; i < len; i++) {
      Serial.print(buf[i], HEX);
      Serial.print(" ");
    }
    Serial.println();
  }
}

