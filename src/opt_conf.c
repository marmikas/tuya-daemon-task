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
        printf("asdad\n");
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

// 1) struct argp_option -> describes options program accepts

// 2) options ->
// {name -> name that can represent the long option like --device-id,
// key -> char that represent a short option like -i etc.,
// arg -> if this is non-zero, option must be provided,
// flags -> flags to be used with options, rarely needed,
// doc -> becomes part of the auto generated help message}

// 3) parse_opt(key, arg, state) -> this function is called whenever argp encounters an option
// key -> the key defined in options
// arg -> the argument supplied to the option by the user
// argp_state *state -> argp creates this structure from argc, argv, and a void input pointer
// which we can use to point to config struct

// 4) struct argp -> connects options and parser
//
//               struct argp
//                   |
//       ____________|__________
//      |                       |
//  options                 parse_opt()
// (What options?)    (What to do with options?)
//
// Fields:
//      struct argp_option *options;
//      error_t (*parser)(int key, char *arg, struct argp *state)
//      const char *args_doc;
//      const char *doc;
//

// 5) argp_parse(&argp, argc, argv, flags, &index, input) -> starts the parser
