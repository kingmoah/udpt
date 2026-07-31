#ifndef CONNECTION_H
#define CONNECTION_H

#include <stdint.h>
#include "udpt.h"

typedef struct {
    uint32_t connection_id;
    uint32_t next_packet_number;
    connection_state_t state;
} connection_t;

#endif