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

static void copy_string(char *destination, size_t dest_size, const char *source)
{
    strncpy(destination, source, dest_size - 1);
    destination[dest_size - 1] = '\0';
}

static error_t parse_opt(int key, char *arg, struct argp_state *state)
{
    struct config *config = state->input;

    switch (key)
    {
    case 'i':
        copy_string(config->device_id, sizeof(config->device_id), arg);
        break;

    case 's':
        copy_string(config->device_secret, sizeof(config->device_secret), arg);
        break;

    case 'p':
        copy_string(config->product_id, sizeof(config->product_id), arg);
        break;

    case 'd':
        config->daemon_mode = 1;
        break;

    default:
        return ARGP_ERR_UNKNOWN;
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

static int is_empty_string(const char *str)
{
    if (str == NULL)
        return 1;

    while (*str != '\0')
    {
        if (!isspace((unsigned char)*str))
            return 0;

        str++;
    }

    return 1;
}

int parse(int argc, char **argv, struct config *config)
{
    if (argc == 1)
    {
        argp_help(&argp, stdout, ARGP_HELP_STD_HELP, argv[0]);
        return -1;
    }

    int ret = argp_parse(&argp, argc, argv, 0, 0, config);

    if (is_empty_string(config->device_id) || is_empty_string(config->device_secret) || is_empty_string(config->product_id))
    {
        fprintf(stderr, "Error: device-id, device-secret and product-id must not be empty.\n");

        argp_help(&argp, stderr, ARGP_HELP_STD_HELP, argv[0]);

        return -1;
    }

    return ret;
}
