#include <stdio.h>
#include <stdint.h>
#include "addr_display.h"

void display_ipv4(uint32_t addr) {
    // you have this integer in little endian
    // ex) 1904999054
    // in 32 bit binary (since this is ipv4), 
    // this translates to 
    // 01110001 10001011 11111010 10001110 
    // 113      139      250      142
    // where we should display
    // 142      250      139      113   
    uint8_t byte0 = addr & 0xFF;
    uint8_t byte1 = addr >> 8 & 0xFF;
    uint8_t byte2 = addr >> 16 & 0xFF;
    uint8_t byte3 = addr >> 24 & 0xFF;

    printf("  IPv4: %d.%d.%d.%d\n", byte0, byte1, byte2, byte3);
}

void display_ipv6(unsigned char* addr_str, unsigned short len) {
    printf("  IPv6: ");
    for (int i = 0; i < len-1; i+=2) {
        printf("%02X%02X", addr_str[i], addr_str[i+1]);
        i == 14 ? printf("\n") : printf(":");
    }
}

