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

static volatile __sig_atomic_t stop_requested = 0;
static void handle_shutdown(int sig);

int main(int argc, char **argv)
{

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

    if (tuya_client_init(config.device_id, config.device_secret) != 0)
    {

        syslog(LOG_ERR, "Failed to initialize Tuya client");
        closelog();
        return 1;
    }

    while (1 && !stop_requested)
    {
        tuya_client_loop();

        if (get_ram_info(&total_ram, &free_ram, &uptime) != 0)
        {
            syslog(LOG_ERR, "Failed to get RAM information (get_ram_info() failed).");
            return -1;
        }

        cpu_usage = get_cpu_usage();

        if (get_network_info(&info) != 0)
        {
            syslog(LOG_ERR, "Failed to get network interface info (get_if_info() failed).");
            return -1;
        }

        tuya_report_system_info(
            cpu_usage,
            total_ram,
            free_ram,
            uptime,
            info.interfaces[0].name,
            info.interfaces[0].ip_address,
            info.interfaces[0].netmask,
            info.interfaces[0].rx_bytes,
            info.interfaces[0].tx_bytes);

        free(info.interfaces);
        info.interfaces = NULL;
        info.count = 0;
        sleep(10);
    }

    if (stop_requested)
    {
        syslog(LOG_INFO, "Shutting down.");
    }

    tuya_client_deinit();
    free(info.interfaces);
    info.interfaces = NULL;
    info.count = 0;

    closelog();
    return 0;
}

static void handle_shutdown(int sig)
{
    (void)sig;
    stop_requested = 1;
}
