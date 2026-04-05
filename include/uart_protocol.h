#ifndef UART_PROTOCOL_H
#define UART_PROTOCOL_H

#include <stdint.h>

#define UART_START_BYTE         0xAA
#define UART_MAX_DATA_LENGTH    32

/* Packet types */
#define PKT_TYPE_CMD            0x01
#define PKT_TYPE_RESP           0x02
#define PKT_TYPE_ACK            0x06
#define PKT_TYPE_NACK           0x15

/* State machine states */
typedef enum {
    STATE_WAIT_START,
    STATE_READ_LEN,
    STATE_READ_TYPE,
    STATE_READ_SEQ,
    STATE_READ_DATA,
    STATE_READ_CHECKSUM
} uart_state_t;

/* Packet structure */
typedef struct {
    uint8_t len;
    uint8_t type;
    uint8_t seq;
    uint8_t data[UART_MAX_DATA_LENGTH];
    uint8_t crc;
} uart_packet_t;

/* Packet Parser structure */
typedef struct {
    uart_state_t state;
    uart_packet_t packet;
    uint8_t bytes_read;
    uint8_t crc;
} uart_parser_t;

/* Init and main API */
void UART_ParserInit(uart_packet_t *prs);
void UART_ParserProcess(uart_parser_t *prs);

/* Packet send API */
void UART_SendPacket(uint8_t type, uint8_t seq, uint8_t *data, uint8_t len);

/* RX Command Process API*/
void UART_HandleCommand(uart_packet_t *pkt);

#endif
