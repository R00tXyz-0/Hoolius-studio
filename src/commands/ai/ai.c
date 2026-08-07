#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "ai.h"
#include "ai_config.h"
#include "http.h"
#include "../doctor/json.h"

const char *ai_resolve_key(void)
{
    const char *env = getenv("GEMINI_API_KEY");
    if (env && env[0])
        return env;

#ifdef HOOLIUS_GEMINI_API_KEY
    return HOOLIUS_GEMINI_API_KEY;
#else
    return NULL;
#endif
}

/* Escapes a string so it can be safely embedded in a JSON string literal.
 * The result must be freed by the caller. Returns NULL on failure.
 */
static char *ai_escape_text(const char *text)
{
    size_t cap = strlen(text) * 2 + 1;
    char *out = (char *)malloc(cap);
    if (!out)
        return NULL;

    size_t i, j = 0;
    for (i = 0; text[i]; i++)
    {
        unsigned char c = (unsigned char)text[i];
        switch (c)
        {
            case '"':  out[j++] = '\\'; out[j++] = '"';  break;
            case '\\': out[j++] = '\\'; out[j++] = '\\'; break;
            case '\n': out[j++] = '\\'; out[j++] = 'n';  break;
            case '\r': out[j++] = '\\'; out[j++] = 'r';  break;
            case '\t': out[j++] = '\\'; out[j++] = 't';  break;
            default:
                if (c < 0x20)
                {
                    j += snprintf(out + j, 7, "\\u%04x", c);
                }
                else
                {
                    out[j++] = (char)c;
                }
        }
        if (j + 8 > cap)
        {
            cap *= 2;
            char *tmp = (char *)realloc(out, cap);
            if (!tmp) { free(out); return NULL; }
            out = tmp;
        }
    }
    out[j] = '\0';
    return out;
}

/* Builds the Gemini request payload for a given prompt. The result must be
 * freed by the caller. Returns NULL on failure.
 */
static char *ai_build_request(const char *prompt)
{
    const char fmt[] = "{\"contents\":[{\"parts\":[{\"text\":\"%s\"}]}]}";

    char *escaped = ai_escape_text(prompt);
    if (!escaped)
        return NULL;

    /* room for the template (minus "%s") plus the escaped prompt */
    size_t need = (sizeof(fmt) - 1 - 2) + strlen(escaped) + 1;
    char *body = (char *)malloc(need);
    if (body)
        snprintf(body, need, fmt, escaped);

    free(escaped);
    return body;
}

/* Builds the Gemini REST URL for the configured model and API key. The result
 * must be freed by the caller. Returns NULL on failure.
 */
static char *ai_build_url(const char *api_key)
{
    size_t need = strlen(HOOLIUS_GEMINI_URL_FMT) - 4 + strlen(HOOLIUS_GEMINI_MODEL)
                + strlen(api_key) + 1;
    char *url = (char *)malloc(need);
    if (!url)
        return NULL;

    snprintf(url, need, HOOLIUS_GEMINI_URL_FMT, HOOLIUS_GEMINI_MODEL, api_key);
    return url;
}

/* Extracts the first generated text from a Gemini API JSON response. The
 * result must be freed by the caller. Returns NULL when no text is available,
 * which also covers error-only payloads.
 */
static char *ai_extract_text(const char *json)
{
    JsonValue *root = json_parse(json);
    if (!root)
        return NULL;

    char *text = NULL;

    JsonValue *candidates = json_get(root, "candidates");
    if (candidates && candidates->type == JSON_ARRAY && candidates->array.count > 0)
    {
        JsonValue *candidate = candidates->array.items[0];
        JsonValue *content = json_get(candidate, "content");
        JsonValue *parts = content ? json_get(content, "parts") : NULL;
        if (parts && parts->type == JSON_ARRAY && parts->array.count > 0)
        {
            JsonValue *part = parts->array.items[0];
            JsonValue *val = json_get(part, "text");
            if (val && val->type == JSON_STRING)
            {
                size_t n = strlen(val->str_val) + 1;
                text = (char *)malloc(n);
                if (text)
                    memcpy(text, val->str_val, n);
            }
        }
    }

    json_free(root);
    return text;
}

char *ai_generate_response(const char *prompt)
{
    if (!prompt)
        return NULL;

    const char *api_key = ai_resolve_key();
    if (!api_key)
        return NULL;

    char *body = ai_build_request(prompt);
    if (!body)
        return NULL;

    char *url = ai_build_url(api_key);
    if (!url)
    {
        free(body);
        return NULL;
    }

    char *raw = http_post_json(url, body);
    free(url);
    free(body);

    if (!raw)
        return NULL;

    char *text = ai_extract_text(raw);
    free(raw);
    return text;
}