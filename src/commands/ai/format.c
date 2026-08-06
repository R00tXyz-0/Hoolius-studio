#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "format.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#include <sys/ioctl.h>
#endif

#define FALLBACK_WIDTH 80
#define MIN_WIDTH      40
#define CODE_INDENT    4

/* Detects the current terminal width, falling back to 80 columns. */
static int term_width(void)
{
    int width = 0;

#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (h != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(h, &info))
        width = info.srWindow.Right - info.srWindow.Left + 1;
#else
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0)
        width = (int)ws.ws_col;
#endif

    if (width <= 0)
    {
        const char *cols = getenv("COLUMNS");
        if (cols && atoi(cols) > 0)
            width = atoi(cols);
    }

    if (width < MIN_WIDTH)
        return FALLBACK_WIDTH;
    return width;
}

/* Converts any remaining literal escape sequences (backslash-n, backslash-t)
 * in the text into real control characters. Keeps ordinary text unchanged.
 */
static void decode_escapes(char *text)
{
    size_t r = 0, w = 0;
    while (text[r])
    {
        if (text[r] == '\\' && text[r + 1])
        {
            switch (text[r + 1])
            {
                case 'n':  text[w++] = '\n'; r += 2; continue;
                case 'r':  text[w++] = '\n'; r += 2; continue;
                case 't':  text[w++] = ' ';  r += 2; continue;
                case '"':  text[w++] = '"';  r += 2; continue;
                case '\\': text[w++] = '\\'; r += 2; continue;
                default:                      break;
            }
        }
        text[w++] = text[r++];
    }
    text[w] = '\0';
}

/* Removes Markdown emphasis and structural characters that add noise in a
   terminal: hashes, asterisks, backticks, tildes and table pipes. Leading and
   trailing whitespace is trimmed. The original text is copied into out.
 */
static void strip_markdown(char *out, const char *in)
{
    size_t n = 0;
    for (; *in; in++)
    {
        char c = *in;
        if (c == '#' || c == '*' || c == '`' || c == '~' || c == '|')
            continue;
        out[n++] = c;
    }

    /* trim trailing spaces */
    while (n > 0 && out[n - 1] == ' ')
        n--;
    out[n] = '\0';
}

/* Writes a line to the terminal, wrapping words to the given width. The first
   and continuation lines are indented by indent_first / indent_rest columns.
 */
static void emit_wrapped(FILE *f, int width, const char *text,
                         int indent_first, int indent_rest)
{
    while (*text == ' ')
        text++;

    for (int i = 0; i < indent_first; i++)
        fputc(' ', f);
    int col = indent_first;

    int first = 1;
    const char *p = text;

    while (*p)
    {
        while (*p == ' ') p++;
        if (!*p) break;

        const char *word = p;
        size_t wlen = 0;
        while (*p && *p != ' ') { p++; wlen++; }

        if (!first)
        {
            int space_width = 1;
            if (col + space_width + (int)wlen > width)
            {
                fputc('\n', f);
                for (int i = 0; i < indent_rest; i++)
                    fputc(' ', f);
                col = indent_rest;
            }
            else
            {
                fputc(' ', f);
                col += 1;
            }
        }

        fwrite(word, 1, wlen, f);
        col += (int)wlen;
        first = 0;
    }

    fputc('\n', f);
}

void print_ai_response(const char *response)
{
    if (!response)
    {
        putchar('\n');
        return;
    }

    int width = term_width();
    size_t len = strlen(response);
    char *text = (char *)malloc(len + 1);
    if (!text)
    {
        /* safely degrade: print raw */
        fputs(response, stdout);
        putchar('\n');
        return;
    }

    strcpy(text, response);
    decode_escapes(text);

    int in_code = 0;
    int last_blank = 1; /* no content emitted yet */
    const char *p = text;

    while (*p)
    {
        const char *nl = strchr(p, '\n');
        size_t llen = nl ? (size_t)(nl - p) : strlen(p);

        char *line = (char *)malloc(llen + 2);
        if (!line)
        {
            free(text);
            return;
        }

        memcpy(line, p, llen);
        line[llen] = '\0';

        if (nl) p = nl + 1; else p += llen;

        /* trim trailing carriage return */
        size_t t = strlen(line);
        while (t > 0 && (line[t - 1] == '\r' || line[t - 1] == ' ' ||
                         line[t - 1] == '\t'))
            line[t - 1] = '\0';

        /* code fence toggles */
        const char *trimmed = line;
        while (*trimmed == ' ' || *trimmed == '\t') trimmed++;
        if (strncmp(trimmed, "```", 3) == 0 ||
            strncmp(trimmed, "~~~", 3) == 0)
        {
            in_code = !in_code;
            free(line);
            continue;
        }

        /* blank line: keep a single separator between blocks */
        int blank = 1;
        for (const char *q = line; *q; q++)
        {
            if (!isspace((unsigned char)*q))
            {
                blank = 0;
                break;
            }
        }

        if (blank)
        {
            if (!last_blank && !in_code)
                fputc('\n', stdout);
            last_blank = 1;
            free(line);
            continue;
        }

        /* skip horizontal rules (---, ===) */
        if (!in_code)
        {
            int is_rule = 1;
            char rule_char = 0;
            for (const char *q = line; *q; q++)
            {
                if (*q == ' ' || *q == '\t')
                    continue;
                if (rule_char == 0)
                    rule_char = *q;
                if (*q != rule_char)
                {
                    is_rule = 0;
                    break;
                }
            }
            if (is_rule && rule_char != 0 &&
                (rule_char == '-' || rule_char == '=' ||
                 rule_char == '*' || rule_char == '_'))
            {
                free(line);
                continue;
            }
        }

        if (in_code)
        {
            for (int i = 0; i < CODE_INDENT; i++)
                fputc(' ', stdout);
            fputs(line, stdout);
            fputc('\n', stdout);
            last_blank = 0;
            free(line);
            continue;
        }

        /* compute indentation and detect bullets */
        int leading = 0;
        const char *content = line;
        while (*content == ' ' || *content == '\t') { content++; leading++; }

        int is_bullet = 0;
        if ((content[0] == '-' || content[0] == '*') &&
            (content[1] == ' ' || content[1] == '\0'))
            is_bullet = 1;

        size_t raw = strlen(content);
        char *cleaned = (char *)malloc(raw + 1);
        if (!cleaned)
        {
            free(line);
            continue;
        }

        strip_markdown(cleaned, content);
        int list_indent = is_bullet ? (leading + 2) : leading;
        emit_wrapped(stdout, width, cleaned, leading, list_indent);
        free(cleaned);
        last_blank = 0;

        free(line);
    }

    free(text);
}