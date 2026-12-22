# Binary Protocol Parser
A small C library for encoding and decoding binary protocols

## Features
- binary packet encoding
- binary packet decoding (planned)
- checksum calculation and verification

## Protocol format
Each packet consist of following fields:
| FIELD | SIZE | DESCRIPTION |
| --- | ---: | --- |
| Header | 2 bytes | '0xAA 0x55' |
| Length | 1 byte | payload size |
| Type | 1 byte | message type |
| Payload | 0-64 bytes | message data |
| Checksum | 1 byte | length, type and payload XOR |

### Supported messages types
| VALUE | TYPE |
| --- | --- |
| 0x01 | Temperature |
| 0x02 | Humidity |
| 0x03 | Sensor data |

## Building
- C compiler
- CMake

Build the project:
```bash
git clone https://github.com/sataneatsdogguts/BinaryProtocolParserLib.git
cd BinaryProtocolParser

cmake -S . -B build
cmake --build build
```

## Testing

Run tests using CTest:
```bash
ctest --test-dir build --output-on-failure
```

## Examples 
Examples of usage will be added as the library develops

The project is under development now
