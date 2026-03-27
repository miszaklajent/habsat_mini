/* 
 * IRCTramp_driver.h
 * Driver for controlling the IRC Tramp VTX via software UART on ESP32
 */

#ifndef IRCTRAMP_DRIVER_H
#define IRCTRAMP_DRIVER_H

#include <stdint.h>


/* 
 * Initialize the software UART and prepare for communication with the IRC Tramp VTX
 */
void trampInit();

/* 
 * Send a command to the IRC Tramp VTX
 * @param cmd Command byte (ASCII character)
 * @param param 16-bit parameter value
 */
void trampSendCommand(uint8_t cmd, uint16_t param);

/*
* Send power level command to the IRC Tramp VTX
* @param power Power level (1-5)
*/
void trampSendPower(uint8_t power);

#endif // IRCTRAMP_DRIVER_H
