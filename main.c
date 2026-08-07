#include <stdio.h>
#include <string.h>
#include "src/commands/functions.h"


int main(int argc, char *argv[])
{
    if (argc < 2){
        fprintf(stderr, "Usage: hoolius <command>\n");
        return 1;
    } 
    

    // Hoolius version : 
    if (strcmp(argv[1], "version") == 0)
    {
        show_version();
        return 0;
    } 
        
        
    // Hoolius init :
    if (strcmp(argv[1], "init") == 0)
    {
        init_project();
        return 0;
    }

    // Hoolius doctor :
    if (strcmp(argv[1], "doctor") == 0)
    {
        doctor_show();
        return 0;
    }

    // Hoolius help :
    if (strcmp(argv[1], "help") == 0)
    {
        help_show();
        return 0;
    }


    // Hoolisu support :
    if (strcmp(argv[1], "support") == 0)
    {
        get_spport();
        return 0;
    }


    // Hoolius ask :
    if (strcmp(argv[1], "ask") == 0)
    {
        return ask_command(argc, argv);
    }

    // Hoolius explain :
    if (strcmp(argv[1], "explain") == 0)
    {
        return explain_command(argc, argv);
    }

    fprintf(stderr, "Error: unknown command '%s'\n", argv[1]);
    return 1;
}



