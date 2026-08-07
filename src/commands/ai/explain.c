#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "explain.h"
#include "ai.h"
#include "format.h"
#include "../doctor/helpers.h"

static const char EXPLAIN_PROMPT[] =
    "Explain the following source code.\n"
    "Describe:\n"
    "- The overall purpose\n"
    "- Main functions/classes\n"
    "- Important logic\n"
    "- Potential improvements\n"
    "- Keep the explanation beginner-friendly.";

void explain_show_usage(void)
{
    printf("Usage:\n");
    printf("  hoolius explain <file>\n");
}

static char *explain_read_file(const char *path, size_t *out_len)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return NULL;

    if (fseek(f, 0, SEEK_END) != 0)
    {
        fclose(f);
        return NULL;
    }

    long size = ftell(f);
    if (size < 0)
    {
        fclose(f);
        return NULL;
    }

    if (fseek(f, 0, SEEK_SET) != 0)
    {
        fclose(f);
        return NULL;
    }

    if (size == 0)
    {
        fclose(f);
        char *empty = (char *)malloc(1);
        if (!empty)
            return NULL;
        empty[0] = '\0';
        *out_len = 0;
        return empty;
    }

    char *buf = (char *)malloc((size_t)size + 1);
    if (!buf)
    {
        fclose(f);
        return NULL;
    }

    size_t got = fread(buf, 1, (size_t)size, f);
    fclose(f);

    if (got != (size_t)size)
    {
        free(buf);
        return NULL;
    }

    buf[got] = '\0';
    *out_len = got;
    return buf;
}

/* Builds the AI prompt combining the fixed instructions, the file name and the
 * file contents. The result must be freed by the caller. Returns NULL on
 * allocation failure.
 */
static char *explain_build_prompt(const char *filename, const char *content,
                                  size_t content_len)
{
    size_t prefix_len = strlen(EXPLAIN_PROMPT);
    size_t name_len   = strlen(filename);
    size_t need = prefix_len + name_len + content_len + 16;

    char *prompt = (char *)malloc(need);
    if (!prompt)
        return NULL;

    size_t off = 0;

    memcpy(prompt + off, EXPLAIN_PROMPT, prefix_len);
    off += prefix_len;

    memcpy(prompt + off, "\n\nFile: ", 8);
    off += 8;

    memcpy(prompt + off, filename, name_len);
    off += name_len;

    memcpy(prompt + off, "\n\n", 2);
    off += 2;

    memcpy(prompt + off, content, content_len);
    off += content_len;

    prompt[off] = '\0';
    return prompt;
}

int explain_command(int argc, char *argv[])
{
    const char *path;

    if (argc < 3 || argv[2] == NULL || argv[2][0] == '\0')
    {
        explain_show_usage();
        return 1;
    }
    path = argv[2];

    if (!file_exists(path))
    {
        fprintf(stderr, "Error: file '%s' does not exist.\n", path);
        return 1;
    }

    size_t content_len = 0;
    char *content = explain_read_file(path, &content_len);

    if (content == NULL)
    {
        fprintf(stderr, "Error: cannot read file '%s'.\n", path);
        return 1;
    }

    if (content_len == 0)
    {
        fprintf(stderr, "Error: file '%s' is empty.\n", path);
        free(content);
        return 1;
    }

    if (ai_resolve_key() == NULL)
    {
        fprintf(stderr, "Error: GEMINI_API_KEY is not set.\n");
        fprintf(stderr, "Set it first, for example:\n");
        fprintf(stderr, "  $env:GEMINI_API_KEY = \"your-key\"\n");
        free(content);
        return 1;
    }

    char *prompt = explain_build_prompt(path, content, content_len);
    free(content);

    if (prompt == NULL)
    {
        fprintf(stderr, "Error: out of memory while building the prompt.\n");
        return 1;
    }

    char *response = ai_generate_response(prompt);
    free(prompt);

    if (response == NULL)
    {
        fprintf(stderr, "Error: could not generate an explanation.\n");
        return 1;
    }

    printf("File: %s\n\n", path);
    print_ai_response(response);
    free(response);

    return 0;
}