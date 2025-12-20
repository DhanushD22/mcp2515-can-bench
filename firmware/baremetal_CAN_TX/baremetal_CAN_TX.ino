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

void can_send(uint16_t id, uint8_t data) {
  mcp_write(TXB0SIDH, id >> 3);
  mcp_write(TXB0SIDL, (id & 0x07) << 5);

  mcp_write(TXB0DLC, 1);
  mcp_write(TXB0D0, data);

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
    can_send(0x123, 0xAA);
    _delay_ms(1000);
  }
}
