#include "network_info.h"

static int get_if_bytes(const char *interface, ull_t *tx_bytes, ull_t *rx_bytes)
{

    char path[256];
    FILE *file;

    snprintf(path, sizeof(path), "/sys/class/net/%s/statistics/tx_bytes", interface);

    file = fopen(path, "r");

    if (file == NULL)
    {
        return -1;
    }

    if (fscanf(file, "%llu", tx_bytes) != 1)
    {
        fclose(file);
        return -1;
    }

    fclose(file);

    snprintf(path, sizeof(path), "/sys/class/net/%s/statistics/rx_bytes", interface);

    file = fopen(path, "r");

    if (file == NULL)
    {
        return -1;
    }

    if (fscanf(file, "%llu", rx_bytes) != 1)
    {
        fclose(file);
        return -1;
    }

    fclose(file);

    return 0;
}

static int count_interfaces(struct ifaddrs *net_info)
{
    int count = 0;
    for (struct ifaddrs *ifa = net_info; ifa != NULL; ifa = ifa->ifa_next)
    {
        if (ifa->ifa_addr == NULL)
            continue;

        if (strcmp(ifa->ifa_name, "lo") == 0)
            continue;

        if (ifa->ifa_addr->sa_family != AF_INET)
            continue;

        count++;
    }

    return count;
}

static void fill_interface(network_info *info, struct ifaddrs *net_info)
{
    size_t index = 0;

    for (struct ifaddrs *ifa = net_info;
         ifa != NULL;
         ifa = ifa->ifa_next)
    {

        if (ifa->ifa_addr == NULL)
            continue;

        if (strcmp(ifa->ifa_name, "lo") == 0)
            continue;

        if (ifa->ifa_addr->sa_family != AF_INET)
            continue;

        strncpy(info->interfaces[index].name, ifa->ifa_name, sizeof(info->interfaces[index].name) - 1);

        struct sockaddr_in *netmask = (struct sockaddr_in *)ifa->ifa_netmask;
        inet_ntop(AF_INET, &netmask->sin_addr, info->interfaces[index].netmask, sizeof(info->interfaces[index].netmask));

        struct sockaddr_in *addr = (struct sockaddr_in *)ifa->ifa_addr;
        inet_ntop(AF_INET, &addr->sin_addr, info->interfaces[index].ip_address, sizeof(info->interfaces[index].ip_address));

        get_if_bytes(info->interfaces[index].name, &info->interfaces[index].tx_bytes, &info->interfaces[index].rx_bytes);

        index++;
    }
}

// struct sockaddr **address, struct sockaddr **netmask, char **name
int get_network_info(network_info *info)
{

    struct ifaddrs *net_info;
    if (getifaddrs(&net_info) != 0)
    {
        freeifaddrs(net_info);
        return -1;
    }

    // To count interfaces
    int count = count_interfaces(net_info);
    info->interfaces = calloc(count, sizeof(*info->interfaces));

    if (info->interfaces == NULL)
    {
        freeifaddrs(net_info);
        return -1;
    }

    info->count = count;

    fill_interface(info, net_info);

    freeifaddrs(net_info);

        return 0;
}
