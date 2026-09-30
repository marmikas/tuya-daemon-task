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

static tuya_mqtt_context_t client_instance;

static void on_connected(tuya_mqtt_context_t *context, void *user_data)
{
    (void)user_data;
    (void)context;
    TY_LOGI("Connected to Tuya Cloud");
}

static void on_disconnect(tuya_mqtt_context_t *context, void *user_data)
{
    (void)context;
    (void)user_data;

    TY_LOGI("Disconnected from Tuya Cloud");
}

static void on_messages(tuya_mqtt_context_t *context, void *user_data, const tuyalink_message_t *msg)
{
    (void)context;
    (void)user_data;

    TY_LOGI("Received data: %s", msg->data_string);

    cJSON *root = cJSON_Parse(msg->data_string);

    if (root == NULL)
    {
        TY_LOGE("cJSON_Parse() failed.");
        return;
    }

    cJSON *action = cJSON_GetObjectItem(root, "actionCode");

    if (cJSON_IsString(action) &&
        strcmp(action->valuestring, "write_to_log") == 0)
    {
        TY_LOGI("write_to_log action received");

        cJSON *params = cJSON_GetObjectItem(root, "inputParams");
        cJSON *message = cJSON_GetObjectItem(params, "msg");

        if (cJSON_IsString(message))
        {
            FILE *file = fopen("/tmp/tuya_action.log", "w");

            if (file != NULL)
            {
                fprintf(file, "%s\n", message->valuestring);
                fclose(file);
            }
            else
                printf("File is NULL");
        }
    }

    cJSON_Delete(root);
}

int tuya_client_init(const char *device_id, const char *device_secret)
{
    int ret;

    ret = tuya_mqtt_init(
        &client_instance,
        &(const tuya_mqtt_config_t){
            .host = "m1.tuyacn.com",
            .port = 8883,

            .cacert = tuya_cacert_pem,
            .cacert_len = sizeof(tuya_cacert_pem),

            .device_id = device_id,
            .device_secret = device_secret,

            .keepalive = 100,
            .timeout_ms = 2000,

            .on_connected = on_connected,
            .on_disconnect = on_disconnect,
            .on_messages = on_messages});

    if (ret != OPRT_OK)
    {
        TY_LOGE("tuya_mqtt_init failed: %d", ret);
        return ret;
    }

    TY_LOGI("Tuya MQTT client initialized");

    ret = tuya_mqtt_connect(&client_instance);

    if (ret != OPRT_OK)
    {
        TY_LOGE("tuya_mqtt_connect failed: %d", ret);
        return ret;
    }

    TY_LOGI("Connecting to Tuya Cloud...");

    return OPRT_OK;
}

int tuya_client_loop(void)
{
    return tuya_mqtt_loop(&client_instance);
}

void tuya_client_deinit(void)
{
    tuya_mqtt_disconnect(&client_instance);
    tuya_mqtt_deinit(&client_instance);
}

void tuya_report_system_info(
    double cpu_usage,
    ull_t ram_total,
    ull_t ram_free,
    unsigned long uptime,
    const char *if_name,
    const char *ip_address,
    const char *netmask,
    ull_t rx_bytes,
    ull_t tx_bytes)
{
    char json[1024];

    snprintf(
        json,
        sizeof(json),
        "{"
        "\"cpu_usage\":{\"value\":%.2f},"
        "\"ram_total\":{\"value\":%llu},"
        "\"ram_free\":{\"value\":%llu},"
        "\"uptime\":{\"value\":%lu},"
        "\"if_name\":{\"value\":\"%s\"},"
        "\"ip_address\":{\"value\":\"%s\"},"
        "\"netmask\":{\"value\":\"%s\"},"
        "\"rx_bytes\":{\"value\":%llu},"
        "\"tx_bytes\":{\"value\":%llu}"
        "}",
        cpu_usage,
        ram_total,
        ram_free,
        uptime,
        if_name,
        ip_address,
        netmask,
        rx_bytes,
        tx_bytes);

    int ret = tuyalink_thing_property_report(&client_instance, NULL, json);

    TY_LOGI("Property report sent, message ID: %d", ret);
}