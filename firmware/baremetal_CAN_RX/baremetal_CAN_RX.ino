#include <SPI.h>

/* ---------- PIN ---------- */
#define CS_PIN 5   // D8 (GPIO15)

/* ---------- MCP OPCODES ---------- */
#define MCP_RESET   0xC0
#define MCP_READ    0x03
#define MCP_WRITE   0x02
#define MCP_BITMOD  0x05

/* ---------- MCP REGISTERS ---------- */
#define CANCTRL    0x0F
#define CANSTAT    0x0E
#define CNF1       0x2A
#define CNF2       0x29
#define CNF3       0x28

#define RXB0CTRL   0x60
#define RXB0SIDH   0x61
#define RXB0SIDL   0x62
#define RXB0DLC    0x65
#define RXB0D0     0x66

#define RXB0D1   0x67
#define RXB0D2   0x68
#define RXB0D3   0x69
#define RXB0D4   0x6A
#define RXB0D5   0x6B
#define RXB0D6   0x6C
#define RXB0D7   0x6D


#define CANINTF    0x2C

/* ---------- LOW LEVEL ---------- */
void select()   { digitalWrite(CS_PIN, LOW); }
void deselect() { digitalWrite(CS_PIN, HIGH); }

uint8_t mcp_read(uint8_t reg) {
  select();
  SPI.transfer(MCP_READ);
  SPI.transfer(reg);
  uint8_t v = SPI.transfer(0x00);
  deselect();
  return v;
}

void mcp_write(uint8_t reg, uint8_t val) {
  select();
  SPI.transfer(MCP_WRITE);
  SPI.transfer(reg);
  SPI.transfer(val);
  deselect();
}

void mcp_bit_modify(uint8_t reg, uint8_t mask, uint8_t val) {
  select();
  SPI.transfer(MCP_BITMOD);
  SPI.transfer(reg);
  SPI.transfer(mask);
  SPI.transfer(val);
  deselect();
}

void mcp_reset() {
  select();
  SPI.transfer(MCP_RESET);
  deselect();
  delay(10);
}

/* ---------- SETUP ---------- */
void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(CS_PIN, OUTPUT);
  deselect();

  SPI.begin();
  SPI.setFrequency(1000000);

  Serial.println("Bare-metal MCP2515 RX");

  mcp_reset();

  // CONFIG mode
  mcp_write(CANCTRL, 0x80);
  while ((mcp_read(CANSTAT) & 0xE0) != 0x80);

  // 500 kbps @ 8 MHz (MATCH TX)
  mcp_write(CNF1, 0x00);
  mcp_write(CNF2, 0x90);
  mcp_write(CNF3, 0x02);

  // ACCEPT ALL STANDARD FRAMES
  mcp_write(RXB0CTRL, 0x60);

  // NORMAL mode
  mcp_write(CANCTRL, 0x00);
  while ((mcp_read(CANSTAT) & 0xE0) != 0x00);

  Serial.println("RX Ready");
}

/* ---------- LOOP ---------- */
void loop() {
  if (mcp_read(CANINTF) & 0x01) {
    uint8_t sidh = mcp_read(RXB0SIDH);
    uint8_t sidl = mcp_read(RXB0SIDL);

    uint16_t id = (sidh << 3) | (sidl >> 5);
    uint8_t dlc = mcp_read(RXB0DLC) & 0x0F;

    Serial.print("ID=");
    Serial.print(id, HEX);
    Serial.print(" DLC=");
    Serial.print(dlc);
    Serial.print(" DATA=");

    for (int i = 0; i < dlc; i++) {
      uint8_t data = mcp_read(RXB0D0 + i);
      if (data < 0x10) Serial.print("0");
        Serial.print(data, HEX);
        Serial.print(" ");
    }
  Serial.println();
  


    // Clear RX0IF
    mcp_bit_modify(CANINTF, 0x01, 0x00);
  }
}

