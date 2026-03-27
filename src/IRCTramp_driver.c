#include <stdint.h>

#include "IRCTramp_driver.h"
#include "softserial.h"
#include "pins.h"

static uint8_t trampReqBuffer[16];
static SoftwareUART uart;


void trampInit()
{
  uart.baud_rate = 9600;
  uart.rx_buff_size = 512;
  uart.tx_pin = VTX_UART_TX_PIN;
  uart.rx_pin = VTX_UART_RX_PIN;
    
  software_uart_init(&uart);  
}

static uint8_t trampChecksum(const uint8_t *trampBuf)
{
  uint8_t cksum = 0;
  for (int i = 1; i < 14; i++) {
    cksum += trampBuf[i];
  }
  return cksum;
}

static const uint8_t *trampGetBuffer(uint8_t cmd, uint16_t param)
{
  for (int i = 0; i < 16; i++) {
    trampReqBuffer[i] = 0;
  }

  trampReqBuffer[0] = 0x0F;
  trampReqBuffer[1] = cmd;
  trampReqBuffer[2] = param & 0xff;
  trampReqBuffer[3] = (param >> 8) & 0xff;
  trampReqBuffer[14] = trampChecksum(trampReqBuffer);

  return trampReqBuffer;
}

void trampSendCommand(uint8_t cmd, uint16_t param)
{
  trampGetBuffer(cmd, param);
  software_uart_tx(&uart, trampReqBuffer, 16);
}

void trampSendPower(uint8_t power)
{
  const uint16_t map[6] = {1, 25, 100, 200, 400, 600}; // x dla power 1–5
  trampSendCommand((uint8_t)'P', map[power]);
}