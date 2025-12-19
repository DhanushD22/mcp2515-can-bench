# MCP2515 Debug Notes

## Errors Encountered
- Error code 7 → No ACK
- ESP8266 resets due to SPI timing + 3.3V issues
- Crystal mismatch causes silent failure

## Fixes
- Switched to Arduino UNO (5V tolerant)
- Verified 8 MHz crystal
- Added second node for ACK

## Key Insight
Most MCP2515 problems are **hardware + topology**, not code.

