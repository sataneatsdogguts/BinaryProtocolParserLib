#include "protocol.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

void print_buffer(const uint8_t *output){
    for (size_t i = 0; i < 5; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
}

void test_encode_single_byte_payload() {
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

void test_encode_empty_payload() {
    uint8_t output[69];

    uint8_t expected[] = { 
        0xAA, 0x55, 0x00, 0x01, 0x01
    };

    ProtocolStatus status = protocol_encode(
            MESSAGE_TEMPERATURE, 
            NULL, 
            0, 
            output, 
            sizeof(output)
    );
    // print_buffer(output);

    assert(status == PROTOCOL_OK);
    assert(memcmp(output, expected, sizeof(expected))==0);
}

void test_encode_max_payload() {
    uint8_t payload[PROTOCOL_MAX_PAYLOAD_SIZE];
    uint8_t output[69];

    memset(payload, 0x01, 64);

    uint8_t expected[] = { 
        0xAA, 0x55, 0x40, 0x01
    };

    ProtocolStatus status = protocol_encode(
            MESSAGE_TEMPERATURE, 
            payload, 
            sizeof(payload), 
            output, 
            sizeof(output)
    );
    // print_buffer(output);
    assert(status == PROTOCOL_OK);
    assert(memcmp(output, expected, PROTOCOL_HEADER_SIZE+2)==0);
    assert(memcmp(output+4, payload, sizeof(payload))==0);
    uint8_t checksum[] = {MESSAGE_TEMPERATURE^PROTOCOL_MAX_PAYLOAD_SIZE};
    for (int i = 0; i < PROTOCOL_MAX_PAYLOAD_SIZE; ++i) {
        checksum[0] ^= payload[i];
    }
    assert(memcmp(output+4+PROTOCOL_MAX_PAYLOAD_SIZE, checksum, sizeof(checksum))==0);
}

//ERRORS
void test_encode_too_large_payload() {
    uint8_t payload[PROTOCOL_MAX_PAYLOAD_SIZE+1];
    uint8_t output[69];

    ProtocolStatus status = protocol_encode(
            MESSAGE_TEMPERATURE, 
            payload, 
            sizeof(payload), 
            output, 
            sizeof(output)
    );
    assert(status == PROTOCOL_ERROR_INVALID_LENGTH);
}
void test_encode_null_payload() {
    uint8_t payload[PROTOCOL_MAX_PAYLOAD_SIZE];
    uint8_t output[69];

    ProtocolStatus status = protocol_encode(
            MESSAGE_TEMPERATURE, 
            NULL, 
            sizeof(payload), 
            output, 
            sizeof(output)
    );
    assert(status == PROTOCOL_ERROR_NULL_POINTER);
}

void test_encode_null_buffer() {
    uint8_t payload[] = {0x34};

    ProtocolStatus status = protocol_encode(
            MESSAGE_TEMPERATURE, 
            payload, 
            sizeof(payload), 
            NULL, 
            64
    );
    assert(status == PROTOCOL_ERROR_NULL_POINTER);
}

void test_encode_too_small_buffer() {
    uint8_t payload[] = {0x14, 0x23};
    uint8_t output[1];

    ProtocolStatus status = protocol_encode(
            MESSAGE_TEMPERATURE, 
            payload, 
            sizeof(payload), 
            output, 
            sizeof(output)
    );
    assert(status == PROTOCOL_ERROR_BUFFER_TOO_SMALL);
}
void test_encode_incalid_message() {
    uint8_t payload[] = {0x14, 0x23};
    uint8_t output[64];

    ProtocolStatus status = protocol_encode(
            (MessageType)0xFF,
            payload, 
            sizeof(payload), 
            output, 
            sizeof(output)
    );
    assert(status == PROTOCOL_ERROR_INVALID_MESSAGE);
}

int main() {
    test_encode_single_byte_payload();
    test_encode_empty_payload();
    test_encode_max_payload();
    test_encode_too_small_buffer();
    test_encode_null_buffer();
    test_encode_null_payload();
    test_encode_too_large_payload();
    test_encode_incalid_message();

    printf("All tests passed!\n");
    return 0;
}
