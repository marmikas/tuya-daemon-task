#ifndef RAM_INFO_H
#define RAM_INFO_H

#include <sys/sysinfo.h>

// info.totalram
// info.freeram
// info.uptime

// for RAM also need:
// info.memunit - Memory unit size in bytes
typedef unsigned long long ram_t;

void get_ram_info(ram_t *ram, ram_t *free_ram, unsigned long *uptime);
#endif
