#ifndef PROTOCOL_H
#define PROTOCOL_H
       
#define PROTOCOL_HEADER_1 0xAA
#define PROTOCOL_HEADER_2 0x55
#define PROTOCOL_MAX_PAYLOAD_SIZE 64
#define PROTOCOL_HEADER_SIZE 2
#define PROTOCOL_CHECKSUM_SIZE 1

#include <stddef.h>
#include <stdint.h>
    
typedef enum MessageType {
    MESSAGE_TEMPERATURE = 0x01,
    MESSAGE_HUMIDITY = 0x02,
    MESSAGE_SENSOR_DATA = 0x03
} MessageType;

typedef enum ProtocolStatus {
    PROTOCOL_OK,
    PROTOCOL_ERROR_NULL_POINTER,
    PROTOCOL_ERROR_INVALID_LENGTH,
    PROTOCOL_ERROR_BUFFER_TOO_SMALL,
    PROTOCOL_ERROR_INVALID_MESSAGE,
    PROTOCOL_ERROR_INVALID_CHECKSUM,
    PROTOCOL_ERROR_INVALID_HEADER,
    PROTOCOL_ERROR_INCOMPLETE_PACKET
} ProtocolStatus;

typedef struct Packet {
    MessageType type;
    size_t payload_size;
    uint8_t payload[PROTOCOL_MAX_PAYLOAD_SIZE];
} Packet;

ProtocolStatus protocol_encode(
        MessageType type, 
        const uint8_t * payload, 
        size_t payload_size, 
        uint8_t * output_buffer, 
        size_t output_buffer_size
);

ProtocolStatus protocol_decode(
        const uint8_t *input_buffer,
        size_t input_buffer_size,
        Packet *packet,
        size_t *bytes_consumed
);

#endif // !PROTOCOL_H
