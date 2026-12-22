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

typedef struct Packet {
    MessageType type;
    size_t payload_size;
    uint8_t payload[PROTOCOL_MAX_PAYLOAD_SIZE];
} Packet;

#endif // !PROTOCOL_H
