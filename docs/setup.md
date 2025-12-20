# Setup Notes

- MCP2515 modules use 8 MHz crystal
- Bitrate configured to 500 kbps
- ESP8266 GPIO15 (D8) caused CS issues
- CS moved to GPIO5 (D1) for stable operation
- Common ground between all boards is mandatory

