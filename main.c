#include <stdio.h>
#include <string.h>
#include "include/version.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: hoolius <command>\n");
        return 1;
    }

    if (strcmp(argv[1], "version") == 0)
    {
        show_version();
        return 0;
    }

    fprintf(stderr, "Error: unknown command '%s'\n", argv[1]);
    return 1;
}
