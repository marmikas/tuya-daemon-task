#include "tuya_client.h"
#include <syslog.h>
#include "../certs/tuya_cacert.h"

static int write_to_log(const tuyalink_message_t *msg);
static void message_type_handler(const tuyalink_message_t *msg);

static void on_connected(tuya_mqtt_context_t *context, void *user_data)
{
    (void)user_data;
    (void)context;
    syslog(LOG_INFO, "Connected to Tuya Cloud");
}

static void on_disconnect(tuya_mqtt_context_t *context, void *user_data)
{
    (void)context;
    (void)user_data;

    syslog(LOG_INFO, "Disconnected from Tuya Cloud");
}

static void on_messages(tuya_mqtt_context_t *context, void *user_data, const tuyalink_message_t *msg)
{
    (void)context;
    (void)user_data;

    syslog(LOG_INFO, "Received data: %s", msg->data_string);

    message_type_handler(msg);
}

static void message_type_handler(const tuyalink_message_t *msg)
{
    switch (msg->type)
    {
    case THING_TYPE_ACTION_EXECUTE:
        if (write_to_log(msg) != 0)
        {
            syslog(LOG_ERR, "write_to_log() failed.");
        }
        break;
    default:
        syslog(LOG_ERR, "Unknown message.");
        break;
    }
}

static int write_to_log(const tuyalink_message_t *msg)
{

    cJSON *root = cJSON_Parse(msg->data_string);

    if (root == NULL)
    {
        syslog(LOG_ERR, "cJSON_Parse() failed.");
        return -1;
    }

    cJSON *action = cJSON_GetObjectItem(root, "actionCode");

    if (cJSON_IsString(action) && strcmp(action->valuestring, "write_to_log") == 0)
    {
        syslog(LOG_INFO, "write_to_log action received");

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
            {
                printf("File is NULL");
                return -1;
            }
        }
    }

    cJSON_Delete(root);
    return 0;
}

int tuya_client_init(const char *device_id, const char *device_secret, tuya_mqtt_context_t *client_instance)
{
    int ret;

    ret = tuya_mqtt_init(
        client_instance,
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
        syslog(LOG_ERR, "tuya_mqtt_init failed: %d", ret);
        return ret;
    }

    syslog(LOG_INFO, "Tuya MQTT client initialized");

    ret = tuya_mqtt_connect(client_instance);

    if (ret != OPRT_OK)
    {
        syslog(LOG_ERR, "tuya_mqtt_connect failed: %d", ret);
        tuya_client_deinit(client_instance);
        return ret;
    }

    syslog(LOG_INFO, "Connecting to Tuya Cloud...");

    return OPRT_OK;
}

int tuya_client_loop(tuya_mqtt_context_t *client_instance)
{
    return tuya_mqtt_loop(client_instance);
}

void tuya_client_deinit(tuya_mqtt_context_t *client_instance)
{
    tuya_mqtt_disconnect(client_instance);
    tuya_mqtt_deinit(client_instance);
}

void tuya_report_system_info(char *system_info, tuya_mqtt_context_t *client_instance)
{

    int ret = tuyalink_thing_property_report(client_instance, NULL, system_info);

    syslog(LOG_INFO, "Property report sent, message ID: %d", ret);
}