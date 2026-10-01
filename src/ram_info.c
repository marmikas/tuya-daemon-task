#include "ram_info.h"
#include <syslog.h>

void get_ram_info(ram_t *total_ram, ram_t *free_ram, unsigned long *uptime)
{
    struct sysinfo info;
    if (sysinfo(&info) == -1)
    {
        syslog(LOG_ERR, "sysinfo() failed to fetch system information.");
        return;
    }

    *total_ram = (info.totalram * info.mem_unit) / (1024ULL * 1024ULL);
    *free_ram = info.freeram * info.mem_unit / (1024ULL * 1024ULL);
    *uptime = info.uptime;
}
