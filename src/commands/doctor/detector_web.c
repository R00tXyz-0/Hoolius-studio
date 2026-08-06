#include "detector.h"
#include "helpers.h"
#include "json.h"

static char *read_package_json(void)
{
    if (!file_exists("package.json")) return NULL;
    return read_file("package.json");
}

static int dep_exists(const JsonValue *pkg, const char *dep_name)
{
    if (!pkg) return 0;
    JsonValue *deps = json_get(pkg, "dependencies");
    if (deps && json_has(deps, dep_name)) return 1;
    deps = json_get(pkg, "devDependencies");
    if (deps && json_has(deps, dep_name)) return 1;
    return 0;
}

static int tech_in_stack(const TechStack *stack, const char *name)
{
    for (int i = 0; i < stack->count; i++)
        if (strcmp(stack->items[i].name, name) == 0)
            return 1;
    return 0;
}

static int detect_javascript(TechStack *stack)
{
    if (!file_exists("package.json"))
        return 0;

    if (tech_in_stack(stack, "TypeScript") ||
        tech_in_stack(stack, "React") ||
        tech_in_stack(stack, "Vite") ||
        tech_in_stack(stack, "Next.js") ||
        tech_in_stack(stack, "Express") ||
        tech_in_stack(stack, "NestJS"))
        return 0;

    add_tech(stack, "JavaScript");
    return 1;
}

static int detect_typescript(TechStack *stack)
{
    if (file_exists("tsconfig.json"))
    { add_tech(stack, "TypeScript"); return 1; }

    char *pkg = read_package_json();
    if (!pkg) return 0;

    JsonValue *json = json_parse(pkg);
    int found = 0;
    if (json)
    {
        if (dep_exists(json, "typescript"))
        { add_tech(stack, "TypeScript"); found = 1; }
        json_free(json);
    }
    free(pkg);
    return found;
}

static int detect_react(TechStack *stack)
{
    char *pkg = read_package_json();
    if (!pkg) return 0;

    JsonValue *json = json_parse(pkg);
    int found = 0;
    if (json)
    {
        if (dep_exists(json, "react"))
        {
            add_tech(stack, "React");
            found = 1;
        }
        json_free(json);
    }
    free(pkg);
    return found;
}

static int detect_vite(TechStack *stack)
{
    if (file_exists("vite.config.js") || file_exists("vite.config.ts") ||
        file_exists("vite.config.mjs") || file_exists("vite.config.cjs"))
    { add_tech(stack, "Vite"); return 1; }

    char *pkg = read_package_json();
    if (!pkg) return 0;

    JsonValue *json = json_parse(pkg);
    int found = 0;
    if (json)
    {
        if (dep_exists(json, "vite"))
        { add_tech(stack, "Vite"); found = 1; }
        json_free(json);
    }
    free(pkg);
    return found;
}

static int detect_nextjs(TechStack *stack)
{
    if (file_exists("next.config.js") || file_exists("next.config.mjs") ||
        file_exists("next.config.ts"))
    { add_tech(stack, "Next.js"); return 1; }

    char *pkg = read_package_json();
    if (!pkg) return 0;

    JsonValue *json = json_parse(pkg);
    int found = 0;
    if (json)
    {
        if (dep_exists(json, "next"))
        { add_tech(stack, "Next.js"); found = 1; }
        json_free(json);
    }
    free(pkg);
    return found;
}

static int detect_express(TechStack *stack)
{
    char *pkg = read_package_json();
    if (!pkg) return 0;

    JsonValue *json = json_parse(pkg);
    int found = 0;
    if (json)
    {
        if (dep_exists(json, "express"))
        { add_tech(stack, "Express"); found = 1; }
        json_free(json);
    }
    free(pkg);
    return found;
}

static int detect_nestjs(TechStack *stack)
{
    char *pkg = read_package_json();
    if (!pkg) return 0;

    JsonValue *json = json_parse(pkg);
    int found = 0;
    if (json)
    {
        if (dep_exists(json, "@nestjs/core"))
        { add_tech(stack, "NestJS"); found = 1; }
        json_free(json);
    }
    free(pkg);
    return found;
}

void register_web_detectors(void)
{
    static DetectorEntry entries[] = {
        {"TypeScript",  detect_typescript},
        {"React",       detect_react},
        {"Vite",        detect_vite},
        {"Next.js",     detect_nextjs},
        {"Express",     detect_express},
        {"NestJS",      detect_nestjs},
    };
    for (size_t i = 0; i < sizeof(entries) / sizeof(entries[0]); i++)
        register_detector(&entries[i]);

    static DetectorEntry js_fallback = {"JavaScript", detect_javascript};
    register_fallback_detector(&js_fallback);
}
