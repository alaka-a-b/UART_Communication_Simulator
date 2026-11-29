
#include "uart_packet.h"

uint8_t xor_checksum(const uint8_t *data, size_t length)
{
    uint8_t checksum = 0;

    for (size_t i = 0; i < length; i++)
    {
        checksum ^= data[i];
    }

    return checksum;
}

size_t build_packet(
    uint8_t command_id,
    const uint8_t *payload,
    size_t payload_length,
    uint8_t *packet,
    size_t packet_capacity
)
{
    if (packet == NULL || payload_length > 255)
        return 0;

    if (payload_length > 0 && payload == NULL)
        return 0;

    size_t total_length = payload_length + 4;

    if (packet_capacity < total_length)
        return 0;

    packet[0] = START_BYTE;
    packet[1] = command_id;
    packet[2] = (uint8_t)payload_length;

    for (size_t i = 0; i < payload_length; i++)
    {
        packet[3 + i] = payload[i];
    }

    packet[3 + payload_length] =
        xor_checksum(&packet[1], payload_length + 2);

    return total_length;
}
