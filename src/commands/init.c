#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../platform/platform.h"
#include "functions.h"

#define HOOLIUS_DIR ".hoolius"
#define CONFIG_PATH ".hoolius/config.json"

static int dir_exists(const char *path)
{
    return platform_is_dir(path);
}

static int create_dir(const char *path)
{
    return platform_create_dir(path);
}

static int create_config(void)
{
    FILE *f = fopen(CONFIG_PATH, "w");
    if (!f)
        return -1;

    fprintf(f, "{\n");
    fprintf(f, "  \"version\": \"%s\",\n", HOOLIUS_VERSION);
    fprintf(f, "  \"initialized\": true\n");
    fprintf(f, "}\n");

    fclose(f);
    return 0;
}

void init_project(void)
{
    if (dir_exists(HOOLIUS_DIR))
    {
        printf("Hoolius is already initialized.\n");
        return;
    }

    if (create_dir(HOOLIUS_DIR) != 0)
    {
        fprintf(stderr, "Error: Could not create .hoolius directory.\n");
        return;
    }
    printf("Created .hoolius directory\n");

    if (create_config() != 0)
    {
        fprintf(stderr, "Error: Could not create config.json.\n");
        return;
    }
    printf("Created config.json\n");

    printf("Hoolius initialized successfully.\n");
}
