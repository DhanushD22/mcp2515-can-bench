#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

/* ---------- PIN DEFINITIONS ---------- */
#define CS_PIN     PB2   // D10
#define MOSI_PIN   PB3   // D11
#define MISO_PIN   PB4   // D12
#define SCK_PIN    PB5   // D13

#define CS_LOW()   PORTB &= ~(1 << CS_PIN)
#define CS_HIGH()  PORTB |=  (1 << CS_PIN)

/* ---------- MCP2515 OPCODES ---------- */
#define MCP_RESET   0xC0
#define MCP_WRITE   0x02
#define MCP_RTS_TX0 0x81

/* ---------- MCP2515 REGISTERS ---------- */
#define CANCTRL    0x0F
#define CNF1       0x2A
#define CNF2       0x29
#define CNF3       0x28

#define TXB0SIDH   0x31
#define TXB0SIDL   0x32
#define TXB0DLC    0x35
#define TXB0D0     0x36
#define TXB0D1   0x37
#define TXB0D2   0x38
#define TXB0D3   0x39
#define TXB0D4   0x3A
#define TXB0D5   0x3B
#define TXB0D6   0x3C
#define TXB0D7   0x3D


/* ---------- SPI ---------- */
void spi_init(void) {
  DDRB |= (1 << MOSI_PIN) | (1 << SCK_PIN) | (1 << CS_PIN);
  DDRB &= ~(1 << MISO_PIN);

  SPCR = (1 << SPE) | (1 << MSTR);
  SPSR = (1 << SPI2X);
}

uint8_t spi_transfer(uint8_t data) {
  SPDR = data;
  while (!(SPSR & (1 << SPIF)));
  return SPDR;
}

/* ---------- MCP2515 ---------- */
void mcp_write(uint8_t reg, uint8_t val) {
  CS_LOW();
  spi_transfer(MCP_WRITE);
  spi_transfer(reg);
  spi_transfer(val);
  CS_HIGH();
}

void mcp_reset(void) {
  CS_LOW();
  spi_transfer(MCP_RESET);
  CS_HIGH();
  _delay_ms(10);
}

void mcp_init(void) {
  mcp_reset();

  // CONFIG mode
  mcp_write(CANCTRL, 0x80);

  // 500 kbps @ 8 MHz (matches Arduino library)
  mcp_write(CNF1, 0x00);
  mcp_write(CNF2, 0x90);
  mcp_write(CNF3, 0x02);

  // NORMAL mode
  mcp_write(CANCTRL, 0x00);
}

void can_send_imu_frame(uint16_t can_id) {
  int16_t imu_x = 1000;
  int16_t imu_y = -500;
  int16_t imu_z = 250;
  uint16_t timestamp = 1234;

  // Standard ID (11-bit)
  mcp_write(TXB0SIDH, can_id >> 3);
  mcp_write(TXB0SIDL, (can_id & 0x07) << 5);

  // DLC = 8 bytes
  mcp_write(TXB0DLC, 8);

  // Payload (big endian)
  mcp_write(TXB0D0, (imu_x >> 8) & 0xFF);
  mcp_write(TXB0D1, imu_x & 0xFF);

  mcp_write(TXB0D2, (imu_y >> 8) & 0xFF);
  mcp_write(TXB0D3, imu_y & 0xFF);

  mcp_write(TXB0D4, (imu_z >> 8) & 0xFF);
  mcp_write(TXB0D5, imu_z & 0xFF);

  mcp_write(TXB0D6, (timestamp >> 8) & 0xFF);
  mcp_write(TXB0D7, timestamp & 0xFF);

  // Request to send TXB0
  CS_LOW();
  spi_transfer(MCP_RTS_TX0);
  CS_HIGH();
}



/* ---------- MAIN ---------- */
int main(void) {
  spi_init();
  CS_HIGH();

  mcp_init();

  while (1) {
  can_send_imu_frame(0x123);
  _delay_ms(1000);
  }

}
