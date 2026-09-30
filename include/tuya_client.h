#ifndef TUYA_CLIENT_H
#define TUYA_CLIENT_H

#include "tuya/cJSON.h"
#include "../certs/tuya_cacert.h"
#include "tuya/tuya_log.h"
#include "tuya/tuya_error_code.h"
#include "tuya/system_interface.h"
#include "tuya/mqtt_client_interface.h"
#include "tuya/tuyalink_core.h"
#include "tuya/tuya_config_defaults.h"
#include "tuya/tuya_endpoint.h"
#include "tuya/tuya_cloud_types.h"
#include "network_info.h"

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