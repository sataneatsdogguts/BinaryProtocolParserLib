#include "protocol.h"
#include <stdbool.h>
#include <stdio.h>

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
};
