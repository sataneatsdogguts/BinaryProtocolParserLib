#include "protocol.h"
#include <stdbool.h>
#include <string.h>

bool isMessageType(MessageType type) {
    return type == MESSAGE_TEMPERATURE || 
            type == MESSAGE_HUMIDITY || 
            type == MESSAGE_SENSOR_DATA;
}

ProtocolStatus protocol_encode(
        MessageType type, 
        const uint8_t * payload, 
        size_t payload_size, 
        uint8_t * output_buffer, 
        size_t output_buffer_size
        ) {
    if ((payload == NULL && payload_size > 0) || output_buffer == NULL) return PROTOCOL_ERROR_NULL_POINTER;
    else if (payload_size > PROTOCOL_MAX_PAYLOAD_SIZE) return PROTOCOL_ERROR_INVALID_LENGTH;
    else if (output_buffer_size < payload_size + PROTOCOL_HEADER_SIZE + 1 + 1 + PROTOCOL_CHECKSUM_SIZE) return PROTOCOL_ERROR_BUFFER_TOO_SMALL;
    if (!isMessageType(type)) return PROTOCOL_ERROR_INVALID_MESSAGE;
    
    *output_buffer++ = PROTOCOL_HEADER_1;
    *output_buffer++ = PROTOCOL_HEADER_2;
    *output_buffer++ = (uint8_t)payload_size;
    *output_buffer++ = (uint8_t)type;
    
    uint8_t checksum = type^payload_size;
    for (size_t i = 0; i < payload_size; i++) {
        *output_buffer++ = *payload;
        checksum ^= *payload++;
    }
    *output_buffer = checksum;
    return PROTOCOL_OK;
}

ProtocolStatus protocol_decode(
        const uint8_t *input_buffer,
        size_t input_buffer_size,
        Packet *packet,
        size_t *bytes_consumed
        ) {
    if (input_buffer == NULL || packet == NULL) return PROTOCOL_ERROR_NULL_POINTER;
    else if (input_buffer_size < PROTOCOL_HEADER_SIZE + 2 + PROTOCOL_CHECKSUM_SIZE) return PROTOCOL_ERROR_INCOMPLETE_PACKET;
    else if (!(input_buffer[0] == PROTOCOL_HEADER_1 && input_buffer[1] == PROTOCOL_HEADER_2)) return PROTOCOL_ERROR_INVALID_HEADER;
    
    uint8_t size = input_buffer[2];
    uint8_t type = input_buffer[3];
    
    if (size > PROTOCOL_MAX_PAYLOAD_SIZE) return PROTOCOL_ERROR_INVALID_LENGTH;
    else if (input_buffer_size < (size + PROTOCOL_HEADER_SIZE + 2 + PROTOCOL_CHECKSUM_SIZE)) return PROTOCOL_ERROR_INCOMPLETE_PACKET;
    
    uint8_t input_checksum = input_buffer[4 + size];
    Packet temp_packet = {0};
    temp_packet.type = type;
    temp_packet.payload_size = size;
    
    uint8_t real_checksum = type^size;
    for (size_t i = 0; i < size; ++i) {
        real_checksum ^= input_buffer[4 + i];
        temp_packet.payload[i] = input_buffer[4 + i];
    }
    if (real_checksum != input_checksum) return PROTOCOL_ERROR_INVALID_CHECKSUM;
    else if (!isMessageType(type)) return PROTOCOL_ERROR_INVALID_MESSAGE;
    
    *packet = temp_packet;
    *bytes_consumed = 5 + size;
    return PROTOCOL_OK;
}
