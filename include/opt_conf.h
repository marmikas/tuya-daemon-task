#ifndef OPT_CONF_H
#define OPT_CONF_H

#define DEVICE_ID_SIZE 256
#define DEVICE_SECRET_SIZE DEVICE_ID_SIZE
#define PRODUCT_ID_SIZE DEVICE_ID_SIZE

#include <argp.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

struct config
{
    char device_id[DEVICE_ID_SIZE];
    char device_secret[DEVICE_SECRET_SIZE];
    char product_id[PRODUCT_ID_SIZE];
    int daemon_mode;
};

int parse(int argc, char **argv, struct config *config);

#endif