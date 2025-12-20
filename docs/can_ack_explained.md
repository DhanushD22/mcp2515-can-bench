# CAN ACK Explained (Why TX FAIL Happens)

This document explains **why MCP2515 reports TX FAIL** when no other CAN node is present,
and how this behavior is fundamental to the CAN protocol.

---

## What Is the ACK Slot?

In CAN (Controller Area Network), every transmitted frame includes an **ACK slot**.

### During transmission:
1. The transmitter sends the entire CAN frame
2. After the CRC field, the transmitter releases the bus
3. **Any receiving node that correctly received the frame pulls the ACK bit LOW**

> The transmitter does NOT acknowledge its own frame.

---

## What Happens If No Node ACKs?

If:
- Only one CAN node is on the bus
- Or all other nodes are in CONFIG / LISTEN mode
- Or bitrates don’t match
- Or wiring is incorrect

Then:
- No node asserts the ACK bit
- The ACK slot remains recessive (HIGH)
- The transmitter detects this as an error

### Result:
- MCP2515 reports **TX FAIL**
- Error codes like:
  - `error = 6`
  - `error = 7`

---

## Why CAN Is Designed This Way

This design ensures:
- Frames are not lost silently
- Transmitter knows if at least one node is alive
- Bus faults are detected early

CAN assumes **distributed responsibility**, not point-to-point delivery.

---

## Real Example from This Project

### Observed Behavior
- Single MCP2515 node:
TX FAIL, error = 7

- Second node added (RX in NORMAL mode):

RX ID: 0x123 Data: AA


### Conclusion
The problem was **not code**, but **missing ACK**.

---

## Key Rule to Remember

> **A CAN transmitter always needs at least one other active node to succeed.**

This is why:
- Loopback mode exists
- Bench testing always uses two nodes
- Professional CAN tools simulate ACKs

Understanding this is critical for:
- Debugging CAN
- ECU flashing
- Automotive diagnostics
- Real-world CAN networks
