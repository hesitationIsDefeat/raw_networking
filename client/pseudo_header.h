#include <stdint.h>

// Pseudo header structure for TCP checksum calculation
typedef struct pseudo_header {
    uint32_t source_address; // 32-bit source IP address
    uint32_t dest_address; // 32-bit destination IP address
    uint8_t fixed; // 8-bit fixed field
    uint8_t protocol; // 8-bit protocol number
    uint16_t tcp_length; // 16-bit TCP length
} pseudo_header;