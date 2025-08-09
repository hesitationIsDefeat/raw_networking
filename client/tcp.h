#include <stdint.h>

// 20-byte TCP header structure without options
typedef struct __attribute__((packed)) tcp_header {
    uint16_t src_port; // source port
    uint16_t dest_port; // destination port
    uint32_t seq_num;
    uint32_t ack_num; // acknowledgment number
    uint8_t len; // 4 bits for tcp header length, 4 bits reserved
    uint8_t flags; // 6 bits for flags (URG, ACK, PSH, RST, SYN, FIN), 2 bits reserved
    uint16_t window; // window size
    uint16_t checksum; // checksum for TCP header and data
    uint16_t urgent_ptr; // urgent pointer
    // Options and padding will be added in the future
} tcp_header; // Ensure no padding is added by the compiler with __attribute__((packed))