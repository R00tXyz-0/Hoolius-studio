#ifndef HOOLIUS_VERSION_H
#define HOOLIUS_VERSION_H


#define HOOLIUS_VERSION "0.1.0"

// HOOLIUS INIT

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <direct.h>
#include "version.h"

#define HOOLIUS_DIR ".hoolius"
#define CONFIG_PATH ".hoolius/config.json"

static int dir_exists(const char *path)
{
    return _access(path, 0) == 0;
}

static int create_dir(const char *path)
{
    return _mkdir(path);
}

static int create_config(void)
{
    FILE *f = fopen(CONFIG_PATH, "w");
    if (!f)
        return -1;

    fprintf(f, "{\n");
    fprintf(f, "  \"version\": \"%s\",\n", HOOLIUS_VERSION);
    fprintf(f, "  \"initialized\": true\n");
    fprintf(f, "}\n");

    fclose(f);
    return 0;
}

void init_project(void)
{
    if (dir_exists(HOOLIUS_DIR))
    {
        printf("Hoolius is already initialized.\n");
        return;
    }

    if (create_dir(HOOLIUS_DIR) != 0)
    {
        fprintf(stderr, "Error: Could not create .hoolius directory.\n");
        return;
    }
    printf("Created .hoolius directory\n");

    if (create_config() != 0)
    {
        fprintf(stderr, "Error: Could not create config.json.\n");
        return;
    }
    printf("Created config.json\n");

    printf("Hoolius initialized successfully.\n");
}

// HOOLIUS VERSION

void show_version(void)
{
    printf("Hoolius Studio v%s\n", HOOLIUS_VERSION);
}

// HOOLIUS HELP

void help_show(){

    printf("----------------------------------");
    printf(" \n    Hoolius Studio v0.1.0");
    printf("\n----------------------------------");
    
    printf("\n");

    printf("\n<Usage>\n hoolius command --option");

    printf("\n");

    printf("\nAvailable Command : ");
    printf("\nhelp............Show available commands");
    printf("\nversion..............Show Hoolius version");
    printf("\ndoctor.............Check development environment");
    printf("\ninit..........Initialize a Hoolius project");

    printf("\n");


    printf("\nExamples");
    printf("\nhoolius version");
    printf("\nhoolius help");
}

// HOOLIUS DOCTOR

#include <stdio.h>
#include <string.h>
#include <io.h>
#include <stdlib.h>

// popen/pclose are POSIX, not C99; explicitly declare for strict ANSI mode
FILE *popen(const char *, const char *);
int pclose(FILE *);

// =============================================================================
// File helpers
// =============================================================================

static int file_exists(const char *path)
{
    return _access(path, 0) == 0;
}

// =============================================================================
// C source detection (recursive directory scan)
// =============================================================================

static int has_cmake_lists(void)
{
    return file_exists("CMakeLists.txt");
}

static int has_makefile(void)
{
    return file_exists("Makefile");
}

static int has_c_source_in_dir(const char *dir)
{
    char pattern[1024];
    struct _finddata_t fd;
    long handle;

    snprintf(pattern, sizeof(pattern), "%s/*.c", dir);
    handle = _findfirst(pattern, &fd);
    if (handle != -1L) {
        _findclose(handle);
        return 1;
    }
    return 0;
}

static int has_c_source_recursive(const char *dir)
{
    char pattern[1024];
    struct _finddata_t fd;
    long handle;
    int found = 0;

    if (has_c_source_in_dir(dir))
        return 1;

    snprintf(pattern, sizeof(pattern), "%s/*", dir);
    handle = _findfirst(pattern, &fd);
    if (handle == -1L)
        return 0;

    do {
        if (fd.attrib & _A_SUBDIR) {
            if (strcmp(fd.name, ".") != 0 && strcmp(fd.name, "..") != 0) {
                char subdir[1024];
                snprintf(subdir, sizeof(subdir), "%s/%s", dir, fd.name);
                if (has_c_source_recursive(subdir)) {
                    found = 1;
                    break;
                }
            }
        }
    } while (_findnext(handle, &fd) == 0);

    _findclose(handle);
    return found;
}

static int has_c_source(void)
{
    return has_c_source_recursive(".");
}

// =============================================================================
// Python source detection (recursive directory scan)
// =============================================================================

static int has_pyproject_toml(void)
{
    return file_exists("pyproject.toml");
}

static int has_requirements_txt(void)
{
    return file_exists("requirements.txt");
}

static int has_setup_py(void)
{
    return file_exists("setup.py");
}

static int has_py_source_in_dir(const char *dir)
{
    char pattern[1024];
    struct _finddata_t fd;
    long handle;

    snprintf(pattern, sizeof(pattern), "%s/*.py", dir);
    handle = _findfirst(pattern, &fd);
    if (handle != -1L) {
        _findclose(handle);
        return 1;
    }
    return 0;
}

static int has_py_source_recursive(const char *dir)
{
    char pattern[1024];
    struct _finddata_t fd;
    long handle;
    int found = 0;

    if (has_py_source_in_dir(dir))
        return 1;

    snprintf(pattern, sizeof(pattern), "%s/*", dir);
    handle = _findfirst(pattern, &fd);
    if (handle == -1L)
        return 0;

    do {
        if (fd.attrib & _A_SUBDIR) {
            if (strcmp(fd.name, ".") != 0 && strcmp(fd.name, "..") != 0) {
                char subdir[1024];
                snprintf(subdir, sizeof(subdir), "%s/%s", dir, fd.name);
                if (has_py_source_recursive(subdir)) {
                    found = 1;
                    break;
                }
            }
        }
    } while (_findnext(handle, &fd) == 0);

    _findclose(handle);
    return found;
}

static int has_py_source(void)
{
    return has_py_source_recursive(".");
}

// =============================================================================
// Project detection
// =============================================================================

typedef enum {
    PROJECT_NONE,
    PROJECT_C,
    PROJECT_PYTHON
} ProjectType;

static ProjectType detect_project(void)
{
    if (has_cmake_lists())        return PROJECT_C;
    if (has_makefile())           return PROJECT_C;
    if (has_c_source())           return PROJECT_C;

    if (has_pyproject_toml())     return PROJECT_PYTHON;
    if (has_requirements_txt())   return PROJECT_PYTHON;
    if (has_setup_py())           return PROJECT_PYTHON;
    if (has_py_source())          return PROJECT_PYTHON;

    return PROJECT_NONE;
}

static const char *project_label(ProjectType t)
{
    switch (t) {
        case PROJECT_C:       return "C";
        case PROJECT_PYTHON:  return "Python";
        default:              return "Unknown";
    }
}

static void print_project_detection(ProjectType project)
{
    printf("----------------------------------------\n");
    printf("Project Detection\n");
    printf("----------------------------------------\n");
    printf("\n");
    if (project != PROJECT_NONE)
        printf("[OK] Project detected: %s\n\n", project_label(project));
    else
        printf("[X] No project detected\n\n");
}

// =============================================================================
// Tool checking
// =============================================================================

static int get_tool_ver(const char *cmd, char *ver, size_t ver_size)
{
    FILE *pipe = popen(cmd, "r");
    if (!pipe)
        return 0;

    char line[256];
    if (!fgets(line, sizeof(line), pipe)) {
        pclose(pipe);
        return 0;
    }
    pclose(pipe);

    size_t len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
        line[--len] = '\0';

    char *p = line;
    while (*p && !(*p >= '0' && *p <= '9'))
        p++;

    size_t i = 0;
    while (*p && ((*p >= '0' && *p <= '9') || *p == '.') && i < ver_size - 1)
        ver[i++] = *p++;
    while (i > 0 && ver[i - 1] == '.')
        i--;
    ver[i] = '\0';

    return 1;
}

static void print_tool(const char *name, int found, const char *ver, int optional)
{
    if (found) {
        if (ver[0])
            printf("[OK] %-8s%s\n", name, ver);
        else
            printf("[OK] %s\n", name);
    } else if (optional) {
        printf("[!]  %-8sNot Found (Optional)\n", name);
    } else {
        printf("[X]  %-8sNot Found\n", name);
    }
}

static void run_c_environment_checks(void)
{
    char ver[64];

    printf("----------------------------------------\n");
    printf("Environment\n");
    printf("----------------------------------------\n");
    printf("\n");

    int gcc_found = get_tool_ver("gcc --version 2>NUL", ver, sizeof(ver));
    print_tool("GCC", gcc_found, ver, 0);

    int git_found = get_tool_ver("git --version 2>NUL", ver, sizeof(ver));
    print_tool("Git", git_found, ver, 0);

    int make_found = get_tool_ver("make --version 2>NUL", ver, sizeof(ver));
    print_tool("Make", make_found, ver, 0);

    int cmake_found = get_tool_ver("cmake --version 2>NUL", ver, sizeof(ver));
    print_tool("CMake", cmake_found, ver, 1);

    printf("\n");
}

static void run_python_environment_checks(void)
{
    char ver[64];

    printf("----------------------------------------\n");
    printf("Environment\n");
    printf("----------------------------------------\n");
    printf("\n");

    int py_found = get_tool_ver("python --version 2>NUL", ver, sizeof(ver));
    if (!py_found)
        py_found = get_tool_ver("python3 --version 2>NUL", ver, sizeof(ver));
    print_tool("Python", py_found, ver, 0);

    int pip_found = get_tool_ver("pip --version 2>NUL", ver, sizeof(ver));
    if (!pip_found)
        pip_found = get_tool_ver("pip3 --version 2>NUL", ver, sizeof(ver));
    print_tool("pip", pip_found, ver, 0);

    int git_found = get_tool_ver("git --version 2>NUL", ver, sizeof(ver));
    print_tool("Git", git_found, ver, 0);

    printf("\n");
}

static void run_generic_environment_checks(void)
{
    char ver[64];

    printf("----------------------------------------\n");
    printf("Environment\n");
    printf("----------------------------------------\n");
    printf("\n");

    if (get_tool_ver("git --version 2>NUL", ver, sizeof(ver)))
        printf("[OK] Git\n");
    if (get_tool_ver("gcc --version 2>NUL", ver, sizeof(ver)))
        printf("[OK] GCC\n");
    if (get_tool_ver("node --version 2>NUL", ver, sizeof(ver)))
        printf("[OK] Node.js\n");
    if (get_tool_ver("npm --version 2>NUL", ver, sizeof(ver)))
        printf("[OK] npm\n");
    if (get_tool_ver("python --version 2>NUL", ver, sizeof(ver)))
        printf("[OK] Python\n");

    printf("\n");
}

// =============================================================================
// Summary
// =============================================================================

static void print_summary_c(void)
{
    printf("----------------------------------------\n");
    printf("Summary\n");
    printf("----------------------------------------\n");
    printf("\n");
    printf("Project: C\n");
    printf("Environment: Ready\n");
}

static void print_summary_python(void)
{
    printf("----------------------------------------\n");
    printf("Summary\n");
    printf("----------------------------------------\n");
    printf("\n");
    printf("Project: Python\n");
    printf("Environment: Ready\n");
}

static void print_summary_none(void)
{
    printf("----------------------------------------\n");
    printf("Summary\n");
    printf("----------------------------------------\n");
    printf("\n");
    printf("No project detected.\n");
    printf("Generic environment check completed.\n");
}

// =============================================================================
// Entry point
// =============================================================================

void doctor_show(void)
{
    ProjectType project = detect_project();

    print_project_detection(project);

    if (project == PROJECT_C) {
        run_c_environment_checks();
        print_summary_c();
    } else if (project == PROJECT_PYTHON) {
        run_python_environment_checks();
        print_summary_python();
    } else {
        run_generic_environment_checks();
        print_summary_none();
    }
}


#endif
