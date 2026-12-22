#include "protocol.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

void tets_encode_single_byte_payload() {
    uint8_t payload[] = {0x19};
    uint8_t output[69];

    uint8_t expected[] = { 
        0xAA, 0x55, 0x01, 0x01, 0x19, 0x19
    };

    ProtocolStatus status = protocol_encode(
            MESSAGE_TEMPERATURE, 
            payload, 
            sizeof(payload), 
            output, 
            sizeof(output)
    );
    assert(status == PROTOCOL_OK);
    assert(memcmp(output, expected, sizeof(expected))==0);
}

int main() {
    tets_encode_single_byte_payload();

    printf("All tests passed!\n");
    return 0;
}
