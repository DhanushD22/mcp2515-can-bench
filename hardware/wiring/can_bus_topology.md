# CAN Bus Topology

This setup uses a **two-node CAN bus**:

[Arduino TX] ─── CAN_H / CAN_L ─── [Arduino RX]

## Termination
- 120Ω at TX end
- 120Ω at RX end
- Required for proper ACK and signal integrity

## Common Failure Modes
- Missing termination → TX FAIL
- Bitrate mismatch → No ACK
- Wrong crystal setting → MCP2515 Init FAIL

