#include "network_info.h"
#include <syslog.h>

static char *interface_to_json(const network_interface *interface);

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

void get_network_info(network_info *info)
{

    struct ifaddrs *net_info;

    if (getifaddrs(&net_info) != 0)
    {
        freeifaddrs(net_info);
        syslog(LOG_ERR, "getifaddrs() failed.");
        return;
    }

    int count = count_interfaces(net_info);
    info->interfaces = calloc(count, sizeof(*info->interfaces));

    if (info->interfaces == NULL)
    {
        freeifaddrs(net_info);
        syslog(LOG_ERR, "calloc() failed.");
        return;
    }

    info->count = count;

    fill_interface(info, net_info);

    freeifaddrs(net_info);
}

cJSON *network_info_to_json(const network_info *info)
{

    cJSON *interfaces = cJSON_CreateArray();

    if (interfaces == NULL)
    {
        return NULL;
    }

    for (size_t i = 0; i < info->count; i++)
    {
        char *interface_json = interface_to_json(&info->interfaces[i]);

        if (interface_json == NULL)
        {
            cJSON_Delete(interfaces);
            return NULL;
        }

        cJSON *array_string = cJSON_CreateString(interface_json);

        free(interface_json);

        if (array_string == NULL)
        {
            cJSON_Delete(interfaces);
            return NULL;
        }

        cJSON_AddItemToArray(interfaces, array_string);
    }

    return interfaces;
}

static char *interface_to_json(const network_interface *interface)
{

    cJSON *interface_object = cJSON_CreateObject();

    if (interface_object == NULL)
    {
        return NULL;
    }

    cJSON_AddStringToObject(interface_object, "name", interface->name);
    cJSON_AddStringToObject(interface_object, "ip_address", interface->ip_address);
    cJSON_AddStringToObject(interface_object, "netmask", interface->netmask);
    cJSON_AddNumberToObject(interface_object, "rx_bytes", interface->rx_bytes);
    cJSON_AddNumberToObject(interface_object, "tx_bytes", interface->tx_bytes);

    char *interface_json = cJSON_PrintUnformatted(interface_object);

    cJSON_Delete(interface_object);

    return interface_json;
}

void free_network_info(network_info *info)
{
    free(info->interfaces);
    info->interfaces = NULL;
    info->count = 0;
}