//src/packet.c

#include "udpt.h"

#include <string.h>
#include <arpa/inet.h>

int packet_serialize(
    const packet_t *packet,
    uint8_t *buffer,
    uint16_t buffer_size)
{
    uint16_t total_size =
        1 +
        sizeof(uint32_t) +
        sizeof(uint16_t) +
        packet->payload_length;

    if (buffer_size < total_size)
        return -1;

    buffer[0] = packet->type;

    uint32_t pn = htonl(packet->packet_number);
    memcpy(buffer + 1, &pn, sizeof(uint32_t));

    uint16_t len = htons(packet->payload_length);
    memcpy(buffer + 5, &len, sizeof(uint16_t));

    memcpy(buffer + 7,
           packet->payload,
           packet->payload_length);

    return total_size;
}

int packet_deserialize(
    packet_t *packet,
    const uint8_t *buffer,
    uint16_t buffer_size)
{
    if (buffer_size < 7)
        return -1;

    packet->type = buffer[0];

    uint32_t pn;
    memcpy(&pn, buffer + 1, sizeof(uint32_t));
    packet->packet_number = ntohl(pn);

    uint16_t len;
    memcpy(&len, buffer + 5, sizeof(uint16_t));
    packet->payload_length = ntohs(len);

    if (buffer_size < 7 + packet->payload_length)
        return -1;

    memcpy(packet->payload,
           buffer + 7,
           packet->payload_length);

    return 0;
}