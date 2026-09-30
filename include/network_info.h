#ifndef NETWORK_INFO_H
#define NETWORK_INFO_H

#include <net/if.h>
#include <sys/types.h>
#include <ifaddrs.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef unsigned long long ull_t;

typedef struct
{
    char name[IFNAMSIZ];
    char ip_address[INET6_ADDRSTRLEN];
    char netmask[INET6_ADDRSTRLEN];

    ull_t tx_bytes;
    ull_t rx_bytes;
} network_interface;

typedef struct
{
    network_interface *interfaces;
    size_t count;
} network_info;

int get_network_info(network_info *info);

#endif