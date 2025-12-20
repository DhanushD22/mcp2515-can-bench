# MCP2515 CAN Bench (Bare-Metal)

This repository demonstrates a complete CAN bus bring-up using **MCP2515**
controllers without relying on MCU built-in CAN peripherals.

The project proves:
- Bare-metal SPI control of MCP2515
- Real CAN TX/RX on hardware
- CAN bus sniffing and logging
- DBC-based signal definition and decoding

This aligns with Weeks 3–4 of an automotive embedded upskilling roadmap.

---

## Hardware Used

- Arduino UNO (TX node)
- NodeMCU / ESP8266 (RX node)
- MCP2515 CAN controller + TJA1050 transceiver
- 8 MHz crystal MCP2515 modules
- 120Ω termination (J1 jumper enabled on both nodes)

Bitrate: **500 kbps**

---

## Folder Structure

├── README.md
├── dbc
│   └── imu_signals.dbc
├── docs
│   ├── can_ack_explained.md
│   ├── mcp2515_debug_notes.md
│   ├── screenshots
│   │   ├── candump_output.png
│   │   └── esp32_serial_output.png
│   ├── setup.md
│   └── test-plan.md
├── firmware
│   ├── adding_data_can_tx
│   │   └── adding_data_can_tx.ino
│   ├── baremetal_CAN_RX
│   │   └── baremetal_CAN_RX.ino
│   ├── baremetal_CAN_TX
│   │   └── baremetal_CAN_TX.ino
│   ├── common
│   │   └── can_ids.h
│   ├── mcp2515_arduino_tx
│   │   └── mcp2515_arduino_tx.ino
│   └── mcp2515_nodeMCU_rx
│       └── mcp2515_nodeMCU_rx.ino
├── hardware
│   └── wiring
│       ├── arduino_uno_mcp2515_rx.md
│       ├── arduino_uno_mcp2515_tx.md
│       └── can_bus_topology.md
├── logs
│   ├── can_log_250kbps.log
│   ├── can_log_500kbps.log
│   └── week_4_logs.log
├── requirements.txt
└── tools
    ├── parse_log.py
    └── sniff_can.sh







> 🔗 For higher-layer diagnostics (UDS over ISO-TP),
> see: https://github.com/DhanushD22/UDS_Learning
