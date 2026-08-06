#include <stdio.h>
#include "checkers.h"
#include "helpers.h"

#define MAX_CHECKERS 64

static CheckerEntry checkers[MAX_CHECKERS];
static int checker_count = 0;

int missing_count = 0;
void checker_reset_count(void) { missing_count = 0; }

void register_checker(const CheckerEntry *entry)
{
    if (checker_count >= MAX_CHECKERS) return;
    checkers[checker_count++] = *entry;
}

void check_section_header(const char *name)
{
    printf("\n----------------------------------------\n");
    printf("%s\n", name);
    printf("----------------------------------------\n");
}

void check_print_ok(const char *name)
{
    const char *ver = tool_version(name);
    if (ver[0])
        printf("[OK]  %-12s %s\n", name, ver);
    else
        printf("[OK]  %s\n", name);
}

void check_print_missing(const char *name)
{
    printf("[X]   %s\n", name);
    missing_count++;
}

void check_print_optional(const char *name)
{
    printf("[!]   %s (Optional)\n", name);
}

static int tech_detected(const TechStack *stack, const char *name)
{
    for (int i = 0; i < stack->count; i++)
        if (stack->items[i].detected && strcmp(stack->items[i].name, name) == 0)
            return 1;
    return 0;
}

void run_checkers(const TechStack *stack)
{
    for (int i = 0; i < checker_count; i++)
    {
        if (!tech_detected(stack, checkers[i].tech_name))
            continue;

        int already_run = 0;
        for (int j = 0; j < i; j++)
            if (checkers[j].check == checkers[i].check)
                already_run = 1;

        if (already_run) continue;

        checkers[i].check();
    }
}

void check_c_env(void)
{
    check_section_header("C Environment");
    if (command_exists("gcc") || command_exists("clang"))
        check_print_ok("gcc");
    else
        check_print_missing("GCC / Clang");
    if (command_exists("make"))
        check_print_ok("make");
    else
        check_print_missing("Make");
    if (file_exists("CMakeLists.txt"))
    {
        if (command_exists("cmake")) check_print_ok("cmake");
        else check_print_missing("CMake");
    }
    else
    {
        if (command_exists("cmake")) check_print_ok("cmake");
        else check_print_optional("CMake");
    }
    if (command_exists("pkg-config")) check_print_ok("pkg-config");
    else check_print_optional("pkg-config");
    if (file_exists("Makefile")) check_print_ok("Makefile");
    else if (file_exists("CMakeLists.txt")) check_print_ok("CMakeLists.txt");
    else check_print_optional("Makefile");
}

void check_cpp_env(void)
{
    check_section_header("C++ Environment");
    if (command_exists("g++") || command_exists("clang++"))
        check_print_ok("g++");
    else
        check_print_missing("G++ / Clang++");
    if (command_exists("make")) check_print_ok("make");
    else check_print_missing("Make");
    if (file_exists("CMakeLists.txt"))
    {
        if (command_exists("cmake")) check_print_ok("cmake");
        else check_print_missing("CMake");
    }
    else
    {
        if (command_exists("cmake")) check_print_ok("cmake");
        else check_print_optional("CMake");
    }
    if (command_exists("pkg-config")) check_print_ok("pkg-config");
    else check_print_optional("pkg-config");
    if (file_exists("Makefile")) check_print_ok("Makefile");
    else if (file_exists("CMakeLists.txt")) check_print_ok("CMakeLists.txt");
    else check_print_optional("Makefile");
}

void check_python_env(void)
{
    check_section_header("Python Environment");
    if (command_exists("python3") || command_exists("python"))
        check_print_ok("python3");
    else
        check_print_missing("Python 3");
    if (command_exists("pip") || command_exists("pip3"))
        check_print_ok("pip");
    else
        check_print_optional("pip");
    if (file_exists("requirements.txt")) check_print_ok("requirements.txt");
    else if (file_exists("pyproject.toml")) check_print_ok("pyproject.toml");
    else if (file_exists("setup.py")) check_print_ok("setup.py");
    else check_print_optional("Project config");
}

void check_java_env(void)
{
    check_section_header("Java Environment");
    if (command_exists("java")) check_print_ok("java");
    else check_print_missing("Java");
    if (command_exists("javac")) check_print_ok("javac");
    else check_print_missing("Javac");
    if (command_exists("mvn")) check_print_ok("mvn");
    else if (command_exists("gradle")) check_print_ok("gradle");
    else check_print_optional("Build tool");
    if (file_exists("pom.xml")) check_print_ok("pom.xml");
    else if (file_exists("build.gradle") || file_exists("build.gradle.kts"))
        check_print_ok("build.gradle");
    else check_print_optional("Project config");
}

void check_go_env(void)
{
    check_section_header("Go Environment");
    if (command_exists("go")) check_print_ok("go");
    else check_print_missing("Go");
    if (file_exists("go.mod")) check_print_ok("go.mod");
    else check_print_optional("go.mod");
}

void check_rust_env(void)
{
    check_section_header("Rust Environment");
    if (command_exists("rustc")) check_print_ok("rustc");
    else check_print_missing("Rustc");
    if (command_exists("cargo")) check_print_ok("cargo");
    else check_print_missing("Cargo");
    if (file_exists("Cargo.toml")) check_print_ok("Cargo.toml");
    else check_print_optional("Cargo.toml");
}

void check_csharp_env(void)
{
    check_section_header("C# Environment");
    if (command_exists("dotnet")) check_print_ok("dotnet");
    else check_print_missing("Dotnet");
    if (has_extension("*.csproj")) check_print_ok(".csproj");
    else check_print_optional(".csproj");
    if (has_extension("*.sln")) check_print_ok(".sln");
    else check_print_optional(".sln");
}

void check_ruby_env(void)
{
    check_section_header("Ruby Environment");
    if (command_exists("ruby")) check_print_ok("ruby");
    else check_print_missing("Ruby");
    if (command_exists("gem")) check_print_ok("gem");
    else check_print_missing("Gem");
    if (command_exists("bundler") || command_exists("bundle"))
        check_print_ok("bundler");
    else check_print_optional("Bundler");
    if (file_exists("Gemfile")) check_print_ok("Gemfile");
    else check_print_optional("Gemfile");
}

void check_php_env(void)
{
    check_section_header("PHP Environment");
    if (command_exists("php")) check_print_ok("php");
    else check_print_missing("PHP");
    if (command_exists("composer")) check_print_ok("composer");
    else check_print_missing("Composer");
    if (file_exists("composer.json")) check_print_ok("composer.json");
    else check_print_optional("composer.json");
}

void check_dart_env(void)
{
    check_section_header("Dart Environment");
    if (command_exists("dart")) check_print_ok("dart");
    else check_print_missing("Dart");
    if (file_exists("pubspec.yaml")) check_print_ok("pubspec.yaml");
    else check_print_optional("pubspec.yaml");
}

void check_swift_env(void)
{
    check_section_header("Swift Environment");
    if (command_exists("swift")) check_print_ok("swift");
    else check_print_missing("Swift");
    if (file_exists("Package.swift")) check_print_ok("Package.swift");
    else check_print_optional("Package.swift");
}

void check_flutter_env(void)
{
    check_section_header("Flutter Environment");
    if (command_exists("flutter")) check_print_ok("flutter");
    else check_print_missing("Flutter");
    if (command_exists("dart")) check_print_ok("dart");
    else check_print_missing("Dart");
    if (file_exists("pubspec.yaml")) check_print_ok("pubspec.yaml");
    else check_print_optional("pubspec.yaml");
}

void check_zig_env(void)
{
    check_section_header("Zig Environment");
    if (command_exists("zig")) check_print_ok("zig");
    else check_print_missing("Zig");
}

void check_lua_env(void)
{
    check_section_header("Lua Environment");
    if (command_exists("lua") || command_exists("lua53") || command_exists("lua54"))
        check_print_ok("lua");
    else check_print_missing("Lua");
    if (command_exists("luarocks")) check_print_ok("luarocks");
    else check_print_optional("LuaRocks");
}

void register_lang_checkers(void)
{
    static CheckerEntry entries[] = {
        {"C",      check_c_env},
        {"C++",    check_cpp_env},
        {"Python", check_python_env},
        {"Java",   check_java_env},
        {"Go",     check_go_env},
        {"Rust",   check_rust_env},
        {"C#",     check_csharp_env},
        {"Ruby",   check_ruby_env},
        {"PHP",    check_php_env},
        {"Dart",   check_dart_env},
        {"Swift",  check_swift_env},
    };
    for (size_t i = 0; i < sizeof(entries) / sizeof(entries[0]); i++)
        register_checker(&entries[i]);
}

void register_extra_checkers(void)
{
    static CheckerEntry entries[] = {
        {"Flutter", check_flutter_env},
        {"Zig",     check_zig_env},
        {"Lua",     check_lua_env},
    };
    for (size_t i = 0; i < sizeof(entries) / sizeof(entries[0]); i++)
        register_checker(&entries[i]);
}
