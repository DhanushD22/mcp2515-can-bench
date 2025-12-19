# Arduino UNO ↔ MCP2515 (TX Node)

## Power
- MCP2515 VCC → Arduino 5V
- MCP2515 GND → Arduino GND

## SPI Connections
- MCP2515 SCK  → Arduino D13
- MCP2515 MOSI → Arduino D11
- MCP2515 MISO → Arduino D12
- MCP2515 CS   → Arduino D10

## CAN Bus
- CAN_H → CAN_H (other node)
- CAN_L → CAN_L (other node)

## Notes
- MCP2515 module uses TJA1050 CAN transceiver
- Board has 8 MHz crystal
- Ensure **120Ω termination** exists on the bus

