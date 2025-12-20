# MCP2515 CAN Wiring

## TX Node (Arduino UNO)
- CS  -> D10
- MOSI -> D11
- MISO -> D12
- SCK -> D13
- VCC -> 5V
- GND -> GND

## RX Node (NodeMCU / ESP8266)
- CS -> D1 (GPIO5)
- MOSI -> D7
- MISO -> D6
- SCK -> D5
- VCC -> 5V (from Arduino)
- GND -> Common GND

## CAN Bus
- CAN_H -> CAN_H
- CAN_L -> CAN_L
- J1 termination jumper enabled on both modules
