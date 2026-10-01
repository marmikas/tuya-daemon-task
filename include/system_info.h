#ifndef SYSTEM_INFO_H
#define SYSTEM_INFO_H

#include "cpu_info.h"
#include "network_info.h"
#include "ram_info.h"

#include <tuya/cJSON.h>

char *system_info_to_json(ram_t ram_total_value, ram_t ram_free_value, double cpu_usage, unsigned long uptime_value, const network_info *network);

#endif