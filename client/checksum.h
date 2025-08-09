#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>

#include "ipv4.h"
#include "pseudo_header.h"
#include "tcp.h"


unsigned short checksum(void *buf, int len);
unsigned short tcp_checksum(ipv4_header *ip, tcp_header *tcp, char *payload, int payload_len);