#include "checksum.h"

/* 
Function to calculate checksum for a buffer

Input:
- buf: pointer to the buffer containing data
- len: length of the buffer in bytes

Output:
- Returns the calculated checksum as an unsigned short
*/
unsigned short checksum(void *buf, int len) {
    unsigned short *ptr = buf; // pointer to the buffer
    unsigned int sum = 0; // variable to hold the sum, prevent overflow
    unsigned short checksum; // variable to hold the final checksum

    for (; len > 1; len -= 2) // process 2 bytes at a time
        sum += *ptr++; // add 2 bytes to the sum

    if (len == 1) { // check if there's an odd byte
        sum += ((unsigned short)*(unsigned char *)ptr) << 8; // add the last byte padded with a zero if length is odd
    }

    // Fold 32-bit sum to 16 bits
    sum = (sum >> 16) + (sum & 0xFFFF); // add carry if any
    sum += (sum >> 16); // add carry again if any
    checksum = ~sum; // one's complement of the sum

    return checksum;
}

/*
Function to calculate TCP checksum

Input:
- ip: pointer to the IP header
- tcp: pointer to the TCP header
- payload: pointer to the TCP payload data
- payload_len: length of the payload in bytes

Output:
- Returns the calculated TCP checksum as an unsigned short
*/
unsigned short tcp_checksum(ipv4_header *ip, tcp_header *tcp, char *payload, int payload_len) { 
    pseudo_header ps_h; // pseudo header for TCP checksum calculation
    ps_h.source_address = ip->src_ip;
    ps_h.dest_address = ip->dest_ip;
    ps_h.fixed = 0;
    ps_h.protocol = IPPROTO_TCP; // 6 for TCP
    ps_h.tcp_length = htons(sizeof(tcp_header) + payload_len);

    int psd_size = sizeof(pseudo_header) + sizeof(tcp_header) + payload_len; // total size of the pseudogram (pseudo header, TCP header, and payload) for checksum
    char *psd = malloc(psd_size); // allocate memory for the pseudogram

    memcpy(psd, &ps_h, sizeof(pseudo_header)); // copy pseudo header into pseudogram
    memcpy(psd + sizeof(pseudo_header), tcp, sizeof(tcp_header)); // copy TCP header into pseudogram
    if (payload_len > 0) // check if there is payload data
        memcpy(psd + sizeof(pseudo_header) + sizeof(tcp_header), payload, payload_len); // copy payload data into pseudogram

    unsigned short chksum = checksum((unsigned short *)psd, psd_size); // calculate checksum for the pseudogram
    free(psd);
    return chksum;
}