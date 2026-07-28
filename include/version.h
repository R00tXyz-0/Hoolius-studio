#ifndef HOOLIUS_VERSION_H
#define HOOLIUS_VERSION_H


#define HOOLIUS_VERSION "0.1.0"

// HOOLIUS INIT

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <direct.h>
#include "version.h"

#define HOOLIUS_DIR ".hoolius"
#define CONFIG_PATH ".hoolius/config.json"

static int dir_exists(const char *path)
{
    return _access(path, 0) == 0;
}

static int create_dir(const char *path)
{
    return _mkdir(path);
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

// HOOLIUS VERSION

void show_version(void)
{
    printf("Hoolius Studio v%s\n", HOOLIUS_VERSION);
}

// HOOLIUS HELP

void help_show(){

    printf("----------------------------------");
    printf(" \n    Hoolius Studio v0.1.0");
    printf("\n----------------------------------");
    
    printf("\n");

    printf("\n<Usage>\n hoolius command --option");

    printf("\n");

    printf("\nAvailable Command : ");
    printf("\nhelp............Show available commands");
    printf("\nversion..............Show Hoolius version");
    printf("\ndoctor.............Check development environment");
    printf("\ninit..........Initialize a Hoolius project");

    printf("\n");


    printf("\nExamples");
    printf("\nhoolius version");
    printf("\nhoolius help");
}

#endif
