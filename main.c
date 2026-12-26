//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include "addr_display.h"
#include "test.h"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <DOMAIN_NAME> <PORT>\n", argv[0]);
        return 0;
    }
    char hostname[1000] = {0};
    char port[10];
    memcpy(hostname, argv[1], 1000);
    memcpy(port, argv[2], 10);
    struct addrinfo hints;
    struct addrinfo *res, *p;
    int status;
    //char ipstr[INET6_ADDRSTRLEN];

    // 1. configure hints
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC; // allow ipv4 or ipv6
    hints.ai_socktype = SOCK_STREAM; // tcp stream sockets
    hints.ai_flags = AI_CANONNAME; // request canonical name

    // 2. resolve the domain
    if ((status = getaddrinfo(hostname, port, &hints, &res)) != 0) {
        fprintf(stderr, "getaddrinfo error: %s\n", gai_strerror(status));
        return 1;
    }

    printf("information for %s:\n", hostname);
    if (res->ai_canonname != NULL) {
        printf(" canonical name: %s\n", res->ai_canonname);
    }

    // loop through the linked list of results
    for (p = res; p != NULL; p = p->ai_next) {
        // char addr[32] = {0};
        // const char *ipver;

        // get pointer to the address itself (different fields for ipv4 vs ipv6)
        if (p->ai_family == AF_INET) {
            struct sockaddr_in *ipv4 = (struct sockaddr_in *) p->ai_addr;
            //ipver = "ipv4";
            display_ipv4(ipv4->sin_addr.s_addr);
        } else {
            struct sockaddr_in6 *ipv6 = (struct sockaddr_in6 *) p->ai_addr;
            //ipver = "ipv6";
            // u_int64_t ipv6_part1;
            // u_int64_t ipv6_part2;
            // memcpy(&ipv6_part1, ipv6->sin6_addr.s6_addr, 8);
            // memcpy(&ipv6_part2, ipv6->sin6_addr.s6_addr+8, 8);

            // printf("  %s: %llu %llu\n", ipver, ipv6_part1, ipv6_part2); 
            display_ipv6(ipv6->sin6_addr.s6_addr, 16);
        }
        
        // convert the ip to a human-readable string and print it
        

    }
    printf("adding 3 to 4 is %d\n", add(3, 4));

}

