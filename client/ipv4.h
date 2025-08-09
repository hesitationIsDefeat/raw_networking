#include <stdint.h>

// 20-byte IPv4 header structure without options
typedef struct __attribute__((packed)) ipv4_header {
    uint8_t len_version; // 4 bits for version, 4 bits for header length
    uint8_t tos; // type of service
    uint16_t total_len; // length of the header and data
    uint16_t id; // identification
    uint16_t frag_flags; // flags and fragment offset
    uint8_t ttl; // time to live
    uint8_t protocol; // protocol type
    uint16_t checksum;
    uint32_t src_ip; // source IP address
    uint32_t dest_ip; // destination IP address
    // Options and padding will be added in the future
} ipv4_header; // Ensure no padding is added by the compiler with __attribute__((packed))