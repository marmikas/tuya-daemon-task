#include "cpu_info.h"

static int get_cpu_time(cpu_time *time)
{

    FILE *file = fopen("/proc/stat", "r");
    if (!file)
    {
        return -1;
    }

    ull_t user, nice, system, idle, iowait, irq, softirq, steal;

    int num = fscanf(file, "cpu %llu %llu %llu %llu %llu %llu %llu %llu", &user, &nice, &system, &idle, &iowait, &irq, &softirq, &steal);

    fclose(file);

    if (num != 8)
    {
        return -1;
    }

    time->idle = idle + iowait;
    time->total = user + nice + system + idle + iowait + irq + softirq + steal;

    return 0;
}

double get_cpu_usage(void)
{
    cpu_time t1, t2;

    if (get_cpu_time(&t1) != 0)
    {
        return -1;
    }

    sleep(1);

    if (get_cpu_time(&t2) != 0)
    {
        return -1;
    }

    ull_t total_d = t2.total - t1.total;
    ull_t idle_d = t2.idle - t1.idle;

    double cpu_usage = 100.0 * (1.0 - (double)idle_d / (double)total_d);

    return cpu_usage;
}
