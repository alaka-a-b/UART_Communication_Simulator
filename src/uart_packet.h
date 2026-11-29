
#ifndef UART_PACKET_H
#define UART_PACKET_H

#include <stdint.h>
#include <stddef.h>

#define START_BYTE  0xAA

#define CMD_PING        0x01
#define CMD_GET_STATUS  0x02
#define CMD_SET_LED     0x03
#define CMD_SEND_DATA   0x04

#define RESP_ACK        0x80
#define RESP_NACK       0x81
#define RESP_STATUS     0x82
#define RESP_DATA       0x83

uint8_t xor_checksum(const uint8_t *data, size_t length);

size_t build_packet(
    uint8_t command_id,
    const uint8_t *payload,
    size_t payload_length,
    uint8_t *packet,
    size_t packet_capacity
);

#endif
