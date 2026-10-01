#ifndef CPU_INFO_H
#define CPU_INFO_H
#include "network_info.h"
#include <stdio.h>
#include <unistd.h>
typedef struct
{
    ull_t total;
    ull_t idle;
} cpu_time;

double get_cpu_usage(void);
cJSON *cpu_info_to_json(double cpu_usage);

#endif