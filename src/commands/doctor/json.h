#ifndef HOOLIUS_JSON_H
#define HOOLIUS_JSON_H

typedef struct JsonValue JsonValue;
typedef struct JsonPair JsonPair;

typedef enum {
    JSON_NULL,
    JSON_BOOL,
    JSON_NUMBER,
    JSON_STRING,
    JSON_ARRAY,
    JSON_OBJECT
} JsonType;

struct JsonPair {
    char      *key;
    JsonValue *value;
};

struct JsonValue {
    JsonType type;
    union {
        int         bool_val;
        double      num_val;
        char       *str_val;
        struct {
            JsonValue **items;
            int         count;
        } array;
        struct {
            JsonPair  *pairs;
            int        count;
        } object;
    };
};

JsonValue *json_parse(const char *input);
void      json_free(JsonValue *val);
JsonValue *json_get(const JsonValue *obj, const char *key);
int       json_has(const JsonValue *obj, const char *key);

#endif
