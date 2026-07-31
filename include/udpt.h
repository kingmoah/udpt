//include/udpt.h
#ifndef UDPT_H
#define UDPT_H

#include <stdint.h>

#define MQ_MAX_PAYLOAD 1200
#define PACKET_HEADER_SIZE 11

typedef enum {
    MQ_CLIENT_HELLO = 1,
    MQ_SERVER_HELLO = 2,
    MQ_HANDSHAKE_DONE = 3
} packet_type_t;


/*Connection flow:
INITIAL
  |
  v
CLIENT_HELLO(conn_id = 0)
  |
  v
SERVER_HELLO(conn_id = 1234)
  |
  v
HANDSHAKE_DONE(conn_id = 1234)
  |
  v
ESTABLISHED
*/
typedef enum {
    CONN_INITIAL,
    CONN_HANDSHAKING,
    CONN_ESTABLISHED,
    CONN_CLOSED
} connection_state_t;


/*Packet layout:
+------+--------------+---------------+----------+
| type | connectionId | packet_number | length   |
+------+--------------+---------------+----------+
*/
typedef struct {
    uint8_t  type;
    uint32_t connection_id;
    uint32_t packet_number;
    uint16_t payload_length;
    uint8_t  payload[MQ_MAX_PAYLOAD];
} packet_t;

int packet_serialize(
    const packet_t *packet,
    uint8_t *buffer,
    uint16_t buffer_size);

int packet_deserialize(
    packet_t *packet,
    const uint8_t *buffer,
    uint16_t buffer_size);

#endif