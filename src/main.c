#include <stdio.h>
#include "ram_info.h"
#include "tuya/log.h"
#include <syslog.h>
#include "opt_conf.h"
#include "daemon.h"
#include "network_info.h"
#include "cpu_info.h"
#include <signal.h>
#include <sys/types.h>
#include "tuya_client.h"
#include "system_info.h"

static volatile __sig_atomic_t stop_requested = 0;
static void handle_shutdown(int sig);

int main(int argc, char **argv)
{
    tuya_mqtt_context_t client_instance;
    struct sigaction sa;
    sa.sa_handler = handle_shutdown;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

    struct config config = {0};
    ram_t total_ram, free_ram;
    unsigned long uptime;
    network_info info = {0};
    double cpu_usage;

    openlog("tuya-daemon", LOG_PID | LOG_NDELAY, LOG_DAEMON);
    syslog(LOG_INFO, "Tuya daemon starting");

    if (parse(argc, argv, &config) != 0)
    {
        syslog(LOG_ERR, "Failed to parse arguments.");
        closelog();
        return 1;
    }

    syslog(LOG_INFO, "Device ID: %s", config.device_id);
    syslog(LOG_INFO, "Product ID: %s", config.product_id);

    if (config.daemon_mode)
    {
        syslog(LOG_INFO, "Daemon mode enabled");
        if (daemonize() != 0)
        {
            closelog();
            return -1;
        }
    }

    if (tuya_client_init(config.device_id, config.device_secret, &client_instance) != 0)
    {

        syslog(LOG_ERR, "Failed to initialize Tuya client");
        closelog();
        return 1;
    }

    while (!stop_requested)
    {
        tuya_client_loop(&client_instance);

        get_ram_info(&total_ram, &free_ram, &uptime);

        cpu_usage = get_cpu_usage();

        get_network_info(&info);

        char *json = system_info_to_json(total_ram, free_ram, cpu_usage, uptime, &info);
        tuya_report_system_info(json, &client_instance);

        free_network_info(&info);
        free(json);
        sleep(10);
    }

    if (stop_requested)
    {
        syslog(LOG_INFO, "Shutting down.");
    }

    tuya_client_deinit(&client_instance);
    free_network_info(&info);

    closelog();
    return 0;
}

static void handle_shutdown(int sig)
{
    (void)sig;
    stop_requested = 1;
}
