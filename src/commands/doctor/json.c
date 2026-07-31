#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "json.h"

static const char *skip_ws(const char *p)
{
    while (*p && (unsigned char)*p <= ' ') p++;
    return p;
}

static JsonValue *parse_value(const char **pp);

static char *parse_string(const char **pp)
{
    const char *p = *pp;
    if (*p != '"') return NULL;
    p++;

    size_t cap = 64, len = 0;
    char *s = (char *)malloc(cap);
    if (!s) return NULL;

    while (*p && *p != '"')
    {
        if (*p == '\\') { p++; if (!*p) break; }
        if (len + 1 >= cap) { cap *= 2; s = (char *)realloc(s, cap); }
        s[len++] = *p++;
    }
    if (*p == '"') p++;
    s[len] = '\0';
    *pp = p;
    return s;
}

static JsonValue *parse_number(const char **pp)
{
    const char *p = *pp;
    char *end;
    double val = strtod(p, &end);
    if (end == p) return NULL;

    JsonValue *v = (JsonValue *)calloc(1, sizeof(JsonValue));
    v->type = JSON_NUMBER;
    v->num_val = val;
    *pp = end;
    return v;
}

static JsonValue *parse_object(const char **pp)
{
    const char *p = skip_ws(*pp);
    if (*p != '{') return NULL;
    p++;

    JsonValue *v = (JsonValue *)calloc(1, sizeof(JsonValue));
    v->type = JSON_OBJECT;
    size_t cap = 8;
    v->object.pairs = (JsonPair *)malloc(cap * sizeof(JsonPair));
    v->object.count = 0;

    p = skip_ws(p);
    if (*p == '}') { *pp = p + 1; return v; }

    while (1)
    {
        p = skip_ws(p);
        if (*p != '"') break;

        if (v->object.count >= (int)cap)
        { cap *= 2; v->object.pairs = (JsonPair *)realloc(v->object.pairs, cap * sizeof(JsonPair)); }

        v->object.pairs[v->object.count].key = parse_string(&p);
        if (!v->object.pairs[v->object.count].key) break;

        p = skip_ws(p);
        if (*p != ':') break;
        p++;

        v->object.pairs[v->object.count].value = parse_value(&p);
        if (!v->object.pairs[v->object.count].value) break;

        v->object.count++;

        p = skip_ws(p);
        if (*p == '}') { p++; break; }
        if (*p != ',') break;
        p++;
    }

    *pp = p;
    return v;
}

static JsonValue *parse_array(const char **pp)
{
    const char *p = skip_ws(*pp);
    if (*p != '[') return NULL;
    p++;

    JsonValue *v = (JsonValue *)calloc(1, sizeof(JsonValue));
    v->type = JSON_ARRAY;
    size_t cap = 8;
    v->array.items = (JsonValue **)malloc(cap * sizeof(JsonValue *));
    v->array.count = 0;

    p = skip_ws(p);
    if (*p == ']') { *pp = p + 1; return v; }

    while (1)
    {
        if (v->array.count >= (int)cap)
        { cap *= 2; v->array.items = (JsonValue **)realloc(v->array.items, cap * sizeof(JsonValue *)); }

        v->array.items[v->array.count] = parse_value(&p);
        if (!v->array.items[v->array.count]) break;
        v->array.count++;

        p = skip_ws(p);
        if (*p == ']') { p++; break; }
        if (*p != ',') break;
        p++;
    }

    *pp = p;
    return v;
}

static JsonValue *parse_value(const char **pp)
{
    const char *p = skip_ws(*pp);
    if (!*p) return NULL;

    JsonValue *v = NULL;

    if (*p == '"')
    {
        char *s = parse_string(&p);
        if (s)
        {
            v = (JsonValue *)calloc(1, sizeof(JsonValue));
            v->type = JSON_STRING;
            v->str_val = s;
        }
    }
    else if (*p == '{')
    {
        v = parse_object(&p);
    }
    else if (*p == '[')
    {
        v = parse_array(&p);
    }
    else if (*p == 't' && strncmp(p, "true", 4) == 0)
    {
        v = (JsonValue *)calloc(1, sizeof(JsonValue));
        v->type = JSON_BOOL;
        v->bool_val = 1;
        p += 4;
    }
    else if (*p == 'f' && strncmp(p, "false", 5) == 0)
    {
        v = (JsonValue *)calloc(1, sizeof(JsonValue));
        v->type = JSON_BOOL;
        v->bool_val = 0;
        p += 5;
    }
    else if (*p == 'n' && strncmp(p, "null", 4) == 0)
    {
        v = (JsonValue *)calloc(1, sizeof(JsonValue));
        v->type = JSON_NULL;
        p += 4;
    }
    else if (*p == '-' || (*p >= '0' && *p <= '9'))
    {
        v = parse_number(&p);
    }

    *pp = p;
    return v;
}

JsonValue *json_parse(const char *input)
{
    if (!input) return NULL;
    return parse_value(&input);
}

void json_free(JsonValue *val)
{
    if (!val) return;
    if (val->type == JSON_STRING && val->str_val)
        free(val->str_val);
    else if (val->type == JSON_ARRAY)
    {
        for (int i = 0; i < val->array.count; i++)
            json_free(val->array.items[i]);
        free(val->array.items);
    }
    else if (val->type == JSON_OBJECT)
    {
        for (int i = 0; i < val->object.count; i++)
        {
            free(val->object.pairs[i].key);
            json_free(val->object.pairs[i].value);
        }
        free(val->object.pairs);
    }
    free(val);
}

JsonValue *json_get(const JsonValue *obj, const char *key)
{
    if (!obj || obj->type != JSON_OBJECT) return NULL;
    for (int i = 0; i < obj->object.count; i++)
    {
        if (strcmp(obj->object.pairs[i].key, key) == 0)
            return obj->object.pairs[i].value;
    }
    return NULL;
}

int json_has(const JsonValue *obj, const char *key)
{
    return json_get(obj, key) != NULL;
}
