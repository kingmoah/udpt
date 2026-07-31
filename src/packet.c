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
        PACKET_HEADER_SIZE +
        packet->payload_length;

    if (buffer_size < total_size)
        return -1;

    buffer[0] = packet->type;

    uint32_t cid = htonl(packet->connection_id);
    memcpy(buffer + 1, &cid, sizeof(uint32_t));

    uint32_t pn = htonl(packet->packet_number);
    memcpy(buffer + 5, &pn, sizeof(uint32_t));

    uint16_t len = htons(packet->payload_length);
    memcpy(buffer + 9, &len, sizeof(uint16_t));

    memcpy(buffer + PACKET_HEADER_SIZE,
           packet->payload,
           packet->payload_length);

    return total_size;
}

int packet_deserialize(
    packet_t *packet,
    const uint8_t *buffer,
    uint16_t buffer_size)
{
    if (buffer_size < PACKET_HEADER_SIZE)
        return -1;

    packet->type = buffer[0];

    uint32_t cid;
    memcpy(&cid,
           buffer + 1,
           sizeof(uint32_t));

    packet->connection_id = ntohl(cid);

    uint32_t pn;
    memcpy(&pn,
           buffer + 5,
           sizeof(uint32_t));

    packet->packet_number = ntohl(pn);

    uint16_t len;
    memcpy(&len,
           buffer + 9,
           sizeof(uint16_t));

    packet->payload_length = ntohs(len);

    if (packet->payload_length > MQ_MAX_PAYLOAD)
        return -1;

    if (buffer_size <
        PACKET_HEADER_SIZE +
        packet->payload_length)
    {
        return -1;
    }

    memcpy(packet->payload,
           buffer + PACKET_HEADER_SIZE,
           packet->payload_length);

    return 0;
}