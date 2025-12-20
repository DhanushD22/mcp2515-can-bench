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

# MCP2515 Debug Notes

This document captures **real-world issues encountered while bringing up a two-node MCP2515 CAN bench**
using Arduino UNO and ESP8266 (NodeMCU), and how each issue was diagnosed and resolved.

This is not a theoretical list — every issue below was observed on actual hardware.

---

## 1. CAN TX FAIL (Error 7 / Error 6)

### Symptom
- `TX FAIL, error = 7`
- `TX FAIL, error = 6`
- MCP2515 initializes successfully but cannot transmit frames.

### Root Cause
CAN is a **multi-node protocol**.
A transmitting node **must receive an ACK bit** from *at least one other node* during the ACK slot.

If:
- Only one node is present on the bus
- Or the receiving node is not in NORMAL mode
- Or wiring/bitrate is mismatched

→ The ACK bit is never asserted  
→ MCP2515 flags transmission failure

### Fix
- Added a **second MCP2515 node** configured in NORMAL mode
- Verified CAN_H ↔ CAN_H and CAN_L ↔ CAN_L wiring
- Enabled termination jumpers (J1)

**Key Insight:**  
> TX FAIL is usually a *bus-level problem*, not a software bug.

---

## 2. ESP8266 Random Resets (Watchdog / Boot Errors)

### Symptom
- Serial output with garbage characters
- Continuous resets: ets Jan 8 2013,rst cause:2, boot mode:(3,6)


### Root Cause
- ESP8266 is **3.3V only**
- MCP2515 modules are often powered at **5V**
- SPI timing + voltage mismatch caused instability
- GPIO15 (D8) has special boot-mode behavior on ESP8266

### Fix
- Avoided GPIO15 (D8) for CS
- Moved CS to **GPIO5 (D1)**
- Reduced SPI clock to 1 MHz
- Powered MCP2515 from stable 5V source with common GND

---

## 3. Crystal Frequency Mismatch

### Symptom
- MCP2515 initializes
- No RX frames observed
- No explicit error reported

### Root Cause
MCP2515 timing depends on **external crystal**:
- 8 MHz vs 16 MHz mismatch silently breaks CAN timing
- Bitrate configuration becomes invalid

### Fix
- Physically verified crystal marking on MCP2515 module
- Configured:
- `MCP_8MHZ` for Arduino library
- Correct CNF registers for bare-metal code

---

## 4. CS Pin Behavior Causing False RX Data

### Symptom
- RX shows random CAN IDs and data
- IDs like `0x606`, `0x61E`, etc.
- Empty or garbage payloads

### Root Cause
- CS pin floating or connected to boot-sensitive GPIO
- SPI reads happening when MCP2515 is not selected

### Fix
- Used stable CS pin (GPIO5 on ESP8266)
- Explicitly controlled CS LOW/HIGH around every SPI transaction

---

## 5. Bare-Metal RX Producing Garbage Frames

### Symptom
- RX node prints many random frames
- Even when TX sends only `0x123`

### Root Cause
- RX filters left open
- RX interrupt flag not cleared correctly
- Reading RX buffer without checking RX0IF

### Fix
- Poll `CANINTF`
- Only read RX buffer when `RX0IF` is set
- Clear RX0IF explicitly using BIT MODIFY

---

## Final Takeaway

> **90% of MCP2515 problems are electrical or configuration-related, not code bugs.**

Successful CAN bring-up requires:
- Correct crystal frequency
- Matching bitrate on all nodes
- Proper termination
- Stable SPI and CS behavior
- At least two active nodes on the bus

This bench validated all of the above in practice.


