/************************************************
CONVERT ADDR TO READABLE FORMAT
FIRST, HOW DOES IT APPEAR IN NORMAL SOCKET?
************************************************/

#define _POSIX_C_SOURCE 200112L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>



int main(int argc, char *argv[]) {
    char hostname[1000] = {0};
    char port[10];
    memcpy(hostname, argv[1], 1000);
    memcpy(port, argv[2], 10);
    struct addrinfo hints;
    struct addrinfo *res, *p;
    int status;
    char ipstr[INET6_ADDRSTRLEN];

    // 1. configure hints
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC; // Allow IPv4 or IPv6
    hints.ai_socktype = SOCK_STREAM; // TCP stream sockets
    hints.ai_flags = AI_CANONNAME; // request canonical name

    // 2. resolve the domain
    if ((status = getaddrinfo(hostname, port, &hints, &res)) != 0) {
        fprintf(stderr, "getaddrinfo error: %s\n", gai_strerror(status));
        return 1;
    }

    printf("Information for %s:\n", hostname);
    if (res->ai_canonname != NULL) {
        printf(" Canonical Name: %s\n", res->ai_canonname);
    }

    // Loop through the linked list of results
    for (p = res; p != NULL; p = p->ai_next) {
        char addr[32] = {0};
        const char *ipver;

        // Get pointer to the address itself (different fields for IPv4 vs IPv6)
        if (p->ai_family == AF_INET) {
            struct sockaddr_in *ipv4 = (struct sockaddr_in *) p->ai_addr;
            ipver = "IPv4";
            printf("  %s: %u\n", ipver, ipv4->sin_addr.s_addr);
        } else {
            struct sockaddr_in6 *ipv6 = (struct sockaddr_in6 *) p->ai_addr;
            ipver = "IPv6";
            u_int64_t ipv6_part1;
            u_int64_t ipv6_part2;
            memcpy(&ipv6_part1, ipv6->sin6_addr.s6_addr, 8);
            memcpy(&ipv6_part2, ipv6->sin6_addr.s6_addr+8, 8);
            printf("  %s: %llu %llu\n", ipver, ipv6_part1, ipv6_part2); 
        }
        
        // Convert the IP to a human-readable string and print it
        

    }


}
