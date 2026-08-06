#include "detector.h"
#include "helpers.h"

#define MAX_DETECTORS 64

static DetectorEntry detectors[MAX_DETECTORS];
static DetectorEntry fallback_detectors[MAX_DETECTORS];
static int detector_count = 0;
static int fallback_count = 0;

void register_detector(const DetectorEntry *entry)
{
    if (detector_count >= MAX_DETECTORS) return;
    detectors[detector_count++] = *entry;
}

void register_fallback_detector(const DetectorEntry *entry)
{
    if (fallback_count >= MAX_DETECTORS) return;
    fallback_detectors[fallback_count++] = *entry;
}

TechStack detect_all(void)
{
    TechStack stack;
    memset(&stack, 0, sizeof(stack));

    for (int i = 0; i < detector_count; i++)
        detectors[i].detect(&stack);

    for (int i = 0; i < fallback_count; i++)
        fallback_detectors[i].detect(&stack);

    return stack;
}

void add_tech(TechStack *stack, const char *name)
{
    if (stack->count >= MAX_TECHS) return;
    for (int i = 0; i < stack->count; i++)
        if (strcmp(stack->items[i].name, name) == 0)
            return;
    strncpy(stack->items[stack->count].name, name, sizeof(stack->items[0].name) - 1);
    stack->items[stack->count].detected = 1;
    stack->count++;
}

static int detect_c(TechStack *stack)
{
    if (file_exists("CMakeLists.txt") || file_exists("Makefile") || has_extension("*.c"))
    { add_tech(stack, "C"); return 1; }
    return 0;
}

static int detect_cpp(TechStack *stack)
{
    if (has_extension("*.cpp") || has_extension("*.cc") || has_extension("*.cxx"))
    { add_tech(stack, "C++"); return 1; }
    return 0;
}

static int detect_python(TechStack *stack)
{
    if (file_exists("pyproject.toml") || file_exists("requirements.txt") ||
        file_exists("setup.py") || has_extension("*.py"))
    { add_tech(stack, "Python"); return 1; }
    return 0;
}

static int detect_java(TechStack *stack)
{
    if (file_exists("pom.xml") || file_exists("build.gradle") ||
        file_exists("build.gradle.kts") || has_extension("*.java"))
    { add_tech(stack, "Java"); return 1; }
    return 0;
}

static int detect_go(TechStack *stack)
{
    if (file_exists("go.mod") || has_extension("*.go"))
    { add_tech(stack, "Go"); return 1; }
    return 0;
}

static int detect_rust(TechStack *stack)
{
    if (file_exists("Cargo.toml") || has_extension("*.rs"))
    { add_tech(stack, "Rust"); return 1; }
    return 0;
}

static int detect_csharp(TechStack *stack)
{
    if (has_extension("*.csproj") || has_extension("*.sln") || has_extension("*.cs"))
    { add_tech(stack, "C#"); return 1; }
    return 0;
}

static int detect_dart(TechStack *stack)
{
    if (file_exists("pubspec.yaml") || has_extension("*.dart"))
    { add_tech(stack, "Dart"); return 1; }
    return 0;
}

static int detect_swift(TechStack *stack)
{
    if (file_exists("Package.swift") || has_extension("*.swift"))
    { add_tech(stack, "Swift"); return 1; }
    return 0;
}

static int detect_ruby(TechStack *stack)
{
    if (file_exists("Gemfile") || file_exists("Rakefile") || has_extension("*.rb"))
    { add_tech(stack, "Ruby"); return 1; }
    return 0;
}

static int detect_php(TechStack *stack)
{
    if (file_exists("composer.json") || has_extension("*.php"))
    { add_tech(stack, "PHP"); return 1; }
    return 0;
}

void register_lang_detectors(void)
{
    static DetectorEntry entries[] = {
        {"C",      detect_c},
        {"C++",    detect_cpp},
        {"Python", detect_python},
        {"Java",   detect_java},
        {"Go",     detect_go},
        {"Rust",   detect_rust},
        {"C#",     detect_csharp},
        {"Dart",   detect_dart},
        {"Swift",  detect_swift},
        {"Ruby",   detect_ruby},
        {"PHP",    detect_php},
    };
    for (size_t i = 0; i < sizeof(entries) / sizeof(entries[0]); i++)
        register_detector(&entries[i]);
}
