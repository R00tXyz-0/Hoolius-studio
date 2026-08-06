#include <stdio.h>
#include <stdlib.h>

#include "ask.h"
#include "ai.h"
#include "format.h"

void ask_show_usage(void)
{
    printf("Usage:\n");
    printf("  hoolius ask \"<your question>\"\n");
}

int ask_command(int argc, char *argv[])
{
    if (argc < 3 || argv[2] == NULL)
    {
        ask_show_usage();
        return 1;
    }

    if (ai_resolve_key() == NULL)
    {
        fprintf(stderr, "Error: GEMINI_API_KEY is not set.\n");
        fprintf(stderr, "Set it first, for example:\n");
        fprintf(stderr, "  $env:GEMINI_API_KEY = \"your-key\"\n");
        return 1;
    }

    char *response = ai_generate_response(argv[2]);

    if (response == NULL)
    {
        fprintf(stderr, "Error: could not generate a response.\n");
        return 1;
    }

    print_ai_response(response);
    free(response);

    return 0;
}