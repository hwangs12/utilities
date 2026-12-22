// struct sockaddr holds socket address info for many types of sockets
struct sockaddr {
    unsigned short      sa_family;
    char                sa_data[14];
}

// to deal with struct sockaddr, programmers created a parallel structure
// IPv4 ONLY
struct sockaddr_in {
    short int           sin_family;     // Address family, AF_INET
    unsigned short int  sin_port;       // Port number
    struct in_addr      sin_addr;       // Internet address
    unsigned char       sin_zero[8];    // Same size as struct sockaddr
}

struct in_addr {
    uint32_t s_addr;        // 32 bit int 4 bytes
}

// IPv6

struct sockaddr_in6 {
    u_int16_t       sin6_family;
    u_int16_t       sin6_port;
    u_int32_t       sin6_flowinfo;
    struct in6_addr sin6_addr;
    u_int32_t       sin6_scope_id;
};

struct in6_addr {
    unsigned char s6_addr[16];
}


