#ifndef OPT_CONF_H
#define OPT_CONF_H

struct config
{
    char *device_id;
    char *device_secret;
    char *product_id;
    int daemon_mode;
};

int parse(int argc, char **argv, struct config *config);

#endif