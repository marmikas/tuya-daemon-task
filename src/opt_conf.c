#include <argp.h>
#include <stdlib.h>
#include "opt_conf.h"
static struct argp_option options[] = {

    {"device-id",
     'i',
     "DEVICE_ID",
     0,
     "Device ID",
     0},
    {"device-secret",
     's',
     "DEVICE_SECRET",
     0,
     "Device secret", 0},
    {"product-id",
     'p',
     "PRODUCT_ID",
     0,
     "Product ID", 0},
    {"daemon",
     'd',
     0,
     0,
     "Daemon ID", 0},
    {}};

static error_t parse_opt(int key, char *arg, struct argp_state *state)
{
    struct config *config = state->input;

    switch (key)
    {
    case 'i':
        config->device_id = arg;
        break;

    case 's':
        config->device_secret = arg;
        break;

    case 'p':
        config->product_id = arg;
        break;

    case 'd':
        config->daemon_mode = 1;
        break;

    default:
        ARGP_ERR_UNKNOWN;
    }

    return 0;
}

static struct argp argp = {
    options,
    parse_opt,
    0,
    "Tuya daemon",
    NULL,
    0,
    0};

int parse(int argc, char **argv, struct config *config)
{
    return argp_parse(&argp, argc, argv, 0, 0, config);
}
