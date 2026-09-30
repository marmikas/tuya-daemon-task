#ifndef TUYA_CLIENT_H
#define TUYA_CLIENT_H

int tuya_client_init(
    const char *device_id,
    const char *device_secret);

int tuya_client_loop(void);

int tuya_client_report(const char *data);

void tuya_client_deinit(void);

void tuya_report_system_info(
    double cpu_usage,
    ull_t ram_total,
    ull_t ram_free,
    unsigned long uptime,
    const char *if_name,
    const char *ip_address,
    const char *netmask,
    ull_t rx_bytes,
    ull_t tx_bytes);

#endif