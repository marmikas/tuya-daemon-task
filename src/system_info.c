
#include "system_info.h"
char *system_info_to_json(ram_t ram_total_value, ram_t ram_free_value, double cpu_usage, unsigned long uptime_value, const network_info *network)
{
    cJSON *root = cJSON_CreateObject();

    cJSON *ram_total = cJSON_CreateObject();
    cJSON_AddNumberToObject(ram_total, "value", ram_total_value);
    cJSON_AddItemToObject(root, "ram_total", ram_total);

    cJSON *ram_free = cJSON_CreateObject();
    cJSON_AddNumberToObject(ram_free, "value", ram_free_value);
    cJSON_AddItemToObject(root, "ram_free", ram_free);

    cJSON *uptime = cJSON_CreateObject();
    cJSON_AddNumberToObject(uptime, "value", uptime_value);
    cJSON_AddItemToObject(root, "uptime", uptime);

    cJSON *cpu = cJSON_CreateObject();
    cJSON_AddNumberToObject(cpu, "value", cpu_usage);
    cJSON_AddItemToObject(root, "cpu_usage", cpu);

    cJSON *interfaces = network_info_to_json(network);

    if (interfaces == NULL)
    {
        cJSON_Delete(root);
        return NULL;
    }

    cJSON *interfaces_property = cJSON_CreateObject();

    if (interfaces_property == NULL)
    {
        cJSON_Delete(interfaces);
        cJSON_Delete(root);
        return NULL;
    }

    cJSON_AddItemToObject(interfaces_property, "value", interfaces);
    cJSON_AddItemToObject(root, "interfaces", interfaces_property);

    char *json = cJSON_PrintUnformatted(root);

    cJSON_Delete(root);

    return json;
}