#ifndef TUYA_CLIENT_H
#define TUYA_CLIENT_H

#include "tuya/cJSON.h"
#include "tuya/tuya_log.h"
#include "tuya/tuya_error_code.h"
#include "tuya/system_interface.h"
#include "tuya/mqtt_client_interface.h"
#include "tuya/tuyalink_core.h"
#include "tuya/tuya_config_defaults.h"
#include "tuya/tuya_endpoint.h"
#include "tuya/tuya_cloud_types.h"
#include "network_info.h"

int tuya_client_init(const char *device_id, const char *device_secret, tuya_mqtt_context_t *client_instance);
int tuya_client_loop(tuya_mqtt_context_t *client_instance);
void tuya_client_deinit(tuya_mqtt_context_t *client_instance);
void tuya_report_system_info(char *system_info, tuya_mqtt_context_t *client_instance);

#endif