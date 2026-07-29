#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include "env.h"

FILE *_popen(const char *command, const char *type);
int _pclose(FILE *stream);

#define MAX_MISSING 64

static int   env_lang_count;
static int   env_missing_count;
static char  env_missing_list[MAX_MISSING][64];

static void reset_tracking(void)
{
    env_lang_count = 0;
    env_missing_count = 0;
}

static void track_missing(const char *name)
{
    for (int i = 0; i < env_missing_count; i++)
        if (strcmp(env_missing_list[i], name) == 0)
            return;

    if (env_missing_count < MAX_MISSING)
    {
        strncpy(env_missing_list[env_missing_count], name, 63);
        env_missing_list[env_missing_count][63] = '\0';
        env_missing_count++;
    }
}

static void print_summary(void)
{
    printf("\n--------------------------------\n");
    printf("          Summary\n");
    printf("----------------------------------\n\n");

    printf("Languages : %d\n", env_lang_count);
    printf("Status    : %s\n", env_missing_count == 0 ? "Ready" : "Not Ready");

    if (env_missing_count > 0)
    {
        printf("\nMissing:\n\n");
        for (int i = 0; i < env_missing_count; i++)
            printf(" - %s\n", env_missing_list[i]);
    }
}

static const char* tool_version(const char *cmd)
{
    static char ver[32];
    char line[256];

    snprintf(line, sizeof(line), "%s --version 2> nul", cmd);
    FILE *f = _popen(line, "r");
    if (!f) return "";

    if (!fgets(line, sizeof(line), f))
    {
        _pclose(f);
        return "";
    }
    _pclose(f);

    size_t len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
        line[--len] = '\0';

    char *last = strrchr(line, ' ');
    if (last)
    {
        strncpy(ver, last + 1, sizeof(ver) - 1);
        ver[sizeof(ver) - 1] = '\0';
    }
    else
    {
        strncpy(ver, line, sizeof(ver) - 1);
        ver[sizeof(ver) - 1] = '\0';
    }

    size_t vlen = strlen(ver);
    while (vlen > 0 && !((ver[vlen - 1] >= '0' && ver[vlen - 1] <= '9') ||
                         (ver[vlen - 1] >= 'a' && ver[vlen - 1] <= 'z') ||
                         (ver[vlen - 1] >= 'A' && ver[vlen - 1] <= 'Z')))
        ver[--vlen] = '\0';

    return ver;
}

static void section_header(const char *name)
{
    printf("\n---------------------------------\n");
    printf("        %s\n", name);
    printf("-----------------------------------\n");
}

static void print_ok(const char *name)
{
    const char *ver = tool_version(name);
    if (ver[0])
        printf("[OK]  %-12s %s\n", name, ver);
    else
        printf("[OK]  %s\n", name);
}

static void print_missing_required(const char *name)
{
    printf("[X]   %s\n", name);
    track_missing(name);
}

static void print_missing_optional(const char *name)
{
    printf("[!]   %s (Optional)\n", name);
    track_missing(name);
}

int command_exists(const char *cmd)
{
    char buf[256];
    snprintf(buf, sizeof(buf), "where %s > nul 2> nul", cmd);
    return system(buf) == 0;
}

int file_exists(const char *path)
{
    return _access(path, 0) == 0;
}

int directory_exists(const char *path)
{
    return _access(path, 0) == 0;
}

static int has_extension(const char *ext)
{
    struct _finddata_t file;
    intptr_t handle = _findfirst(ext, &file);

    if (handle == -1L)
        return 0;

    _findclose(handle);
    return 1;
}

void check_c_env(void)
{
    section_header("C Environment");

    if (command_exists("gcc") || command_exists("clang"))
        print_ok("gcc");
    else
        print_missing_required("GCC / Clang");

    if (command_exists("make"))
        print_ok("make");
    else
        print_missing_required("Make");

    if (file_exists("CMakeLists.txt"))
    {
        if (command_exists("cmake"))
            print_ok("cmake");
        else
            print_missing_required("CMake");
    }
    else
    {
        if (command_exists("cmake"))
            print_ok("cmake");
        else
            print_missing_optional("CMake");
    }

    if (command_exists("pkg-config"))
        print_ok("pkg-config");
    else
        print_missing_optional("pkg-config");

    if (file_exists("Makefile"))
        print_ok("Makefile");
    else if (file_exists("CMakeLists.txt"))
        print_ok("CMakeLists.txt");
    else
        print_missing_optional("Makefile");
}

void check_cpp_env(void)
{
    section_header("C++ Environment");

    if (command_exists("g++") || command_exists("clang++"))
        print_ok("g++");
    else
        print_missing_required("G++ / Clang++");

    if (command_exists("make"))
        print_ok("make");
    else
        print_missing_required("Make");

    if (file_exists("CMakeLists.txt"))
    {
        if (command_exists("cmake"))
            print_ok("cmake");
        else
            print_missing_required("CMake");
    }
    else
    {
        if (command_exists("cmake"))
            print_ok("cmake");
        else
            print_missing_optional("CMake");
    }

    if (command_exists("pkg-config"))
        print_ok("pkg-config");
    else
        print_missing_optional("pkg-config");

    if (file_exists("Makefile"))
        print_ok("Makefile");
    else if (file_exists("CMakeLists.txt"))
        print_ok("CMakeLists.txt");
    else
        print_missing_optional("Makefile");
}

void check_rust_env(void)
{
    section_header("Rust Environment");

    if (command_exists("rustc"))
        print_ok("rustc");
    else
        print_missing_required("Rustc");

    if (command_exists("cargo"))
        print_ok("cargo");
    else
        print_missing_required("Cargo");

    if (file_exists("Cargo.toml"))
        print_ok("Cargo.toml");
    else
        print_missing_optional("Cargo.toml");
}

void check_go_env(void)
{
    section_header("Go Environment");

    if (command_exists("go"))
        print_ok("go");
    else
        print_missing_required("Go");

    if (file_exists("go.mod"))
        print_ok("go.mod");
    else
        print_missing_optional("go.mod");
}

void check_python_env(void)
{
    section_header("Python Environment");

    if (command_exists("python3") || command_exists("python"))
        print_ok("python3");
    else
        print_missing_required("Python 3");

    if (command_exists("pip") || command_exists("pip3"))
        print_ok("pip");
    else
        print_missing_optional("pip");

    if (file_exists("requirements.txt"))
        print_ok("requirements.txt");
    else if (file_exists("pyproject.toml"))
        print_ok("pyproject.toml");
    else if (file_exists("setup.py"))
        print_ok("setup.py");
    else
        print_missing_optional("Project config");
}

void check_node_env(void)
{
    section_header("Node.js Environment");

    if (command_exists("node"))
        print_ok("node");
    else
        print_missing_required("Node.js");

    if (command_exists("npm"))
        print_ok("npm");
    else if (command_exists("pnpm"))
        print_ok("pnpm");
    else if (command_exists("yarn"))
        print_ok("yarn");
    else if (command_exists("bun"))
        print_ok("bun");
    else
        print_missing_optional("Package manager");

    if (file_exists("package.json"))
        print_ok("package.json");
    else
        print_missing_optional("package.json");
}

void check_java_env(void)
{
    section_header("Java Environment");

    if (command_exists("java"))
        print_ok("java");
    else
        print_missing_required("Java");

    if (command_exists("javac"))
        print_ok("javac");
    else
        print_missing_required("Javac");

    if (command_exists("mvn"))
        print_ok("mvn");
    else if (command_exists("gradle"))
        print_ok("gradle");
    else
        print_missing_optional("Build tool");

    if (file_exists("pom.xml"))
        print_ok("pom.xml");
    else if (file_exists("build.gradle") || file_exists("build.gradle.kts"))
        print_ok("build.gradle");
    else
        print_missing_optional("Project config");
}

void check_csharp_env(void)
{
    section_header("C# Environment");

    if (command_exists("dotnet"))
        print_ok("dotnet");
    else
        print_missing_required("Dotnet");

    if (has_extension("*.csproj"))
        print_ok(".csproj");
    else
        print_missing_optional(".csproj");

    if (has_extension("*.sln"))
        print_ok(".sln");
    else
        print_missing_optional(".sln");
}

void check_ruby_env(void)
{
    section_header("Ruby Environment");

    if (command_exists("ruby"))
        print_ok("ruby");
    else
        print_missing_required("Ruby");

    if (command_exists("gem"))
        print_ok("gem");
    else
        print_missing_required("Gem");

    if (command_exists("bundler") || command_exists("bundle"))
        print_ok("bundler");
    else
        print_missing_optional("Bundler");

    if (file_exists("Gemfile"))
        print_ok("Gemfile");
    else
        print_missing_optional("Gemfile");
}

void check_php_env(void)
{
    section_header("PHP Environment");

    if (command_exists("php"))
        print_ok("php");
    else
        print_missing_required("PHP");

    if (command_exists("composer"))
        print_ok("composer");
    else
        print_missing_required("Composer");

    if (file_exists("composer.json"))
        print_ok("composer.json");
    else
        print_missing_optional("composer.json");
}

void check_dart_env(void)
{
    section_header("Dart Environment");

    if (command_exists("dart"))
        print_ok("dart");
    else
        print_missing_required("Dart");

    if (file_exists("pubspec.yaml"))
        print_ok("pubspec.yaml");
    else
        print_missing_optional("pubspec.yaml");
}

void check_flutter_env(void)
{
    section_header("Flutter Environment");

    if (command_exists("flutter"))
        print_ok("flutter");
    else
        print_missing_required("Flutter");

    if (command_exists("dart"))
        print_ok("dart");
    else
        print_missing_required("Dart");

    if (file_exists("pubspec.yaml"))
        print_ok("pubspec.yaml");
    else
        print_missing_optional("pubspec.yaml");
}

void check_swift_env(void)
{
    section_header("Swift Environment");

    if (command_exists("swift"))
        print_ok("swift");
    else
        print_missing_required("Swift");

    if (file_exists("Package.swift"))
        print_ok("Package.swift");
    else
        print_missing_optional("Package.swift");
}

void check_zig_env(void)
{
    section_header("Zig Environment");

    if (command_exists("zig"))
        print_ok("zig");
    else
        print_missing_required("Zig");
}

void check_lua_env(void)
{
    section_header("Lua Environment");

    if (command_exists("lua") || command_exists("lua53") || command_exists("lua54"))
        print_ok("lua");
    else
        print_missing_required("Lua");

    if (command_exists("luarocks"))
        print_ok("luarocks");
    else
        print_missing_optional("LuaRocks");
}

void check_environment(ProjectLanguages langs)
{
    reset_tracking();

    if (langs.c)       { env_lang_count++; check_c_env(); }
    if (langs.cpp)     { env_lang_count++; check_cpp_env(); }
    if (langs.rust)    { env_lang_count++; check_rust_env(); }
    if (langs.go)      { env_lang_count++; check_go_env(); }
    if (langs.python)  { env_lang_count++; check_python_env(); }
    if (langs.java)    { env_lang_count++; check_java_env(); }
    if (langs.csharp)  { env_lang_count++; check_csharp_env(); }
    if (langs.ruby)    { env_lang_count++; check_ruby_env(); }
    if (langs.php)     { env_lang_count++; check_php_env(); }
    if (langs.dart)    { env_lang_count++; check_dart_env(); }
    if (langs.swift)   { env_lang_count++; check_swift_env(); }

    print_summary();
}
