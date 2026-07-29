#include <stdio.h>
#include <io.h>
#include "detector.h"

static int file_exists(const char *filename){
    return _access(filename, 0) == 0;
}

// C Langauge
static int has_c_files(void){
    struct _finddata_t c_file;
    intptr_t handle = _findfirst("*.c", &c_file);

    if (handle == -1L)
        return 0;

    _findclose(handle);
    return 1;
}

// PYTHON (ait daoud oustoura)
static int has_py_files(void){
    struct _finddata_t py_file;
    intptr_t handle = _findfirst("*.py", &py_file);

    if (handle == -1L)
        return 0;

    _findclose(handle);
    return 1;
}

// C plus plus (layn3eltbnmk a regragui)
static int has_cpp_files(void){
    struct _finddata_t cpp_file;
    intptr_t handle = _findfirst("*.cpp", &cpp_file);

    if (handle == -1L)
        return 0;

    _findclose(handle);
    return 1;
}

// JAVA 
static int has_java_files(void){
    struct _finddata_t java_file;
    intptr_t handle = _findfirst("*.java", &java_file);

    if (handle == -1L)
        return 0;

    _findclose(handle);
    return 1;
}

// GO
static int has_go_files(void){
    struct _finddata_t go_file;
    intptr_t handle = _findfirst("*.go", &go_file);

    if (handle == -1L)
        return 0;

    _findclose(handle);
    return 1;
}

// RUST 
static int has_rs_files(void){
    struct _finddata_t rs_file;
    intptr_t handle = _findfirst("*.rs", &rs_file);

    if (handle == -1L)
        return 0;

    _findclose(handle);
    return 1;
}

// C SHARP
static int has_cs_files(void)
{
    struct _finddata_t cs_file;
    intptr_t handle = _findfirst("*.cs", &cs_file);

    if (handle == -1L)
        return 0;

    _findclose(handle);
    return 1;
}

static int has_csproj_files(void)
{
    struct _finddata_t file;
    intptr_t handle = _findfirst("*.csproj", &file);

    if (handle == -1L)
        return 0;

    _findclose(handle);
    return 1;
}
static int has_sln_files(void)
{
    struct _finddata_t sln_file;
    intptr_t handle = _findfirst("*.sln", &sln_file);

    if (handle == -1L)
        return 0;

    _findclose(handle);
    return 1;
}

// DART
static int has_dart_files(void){
    struct _finddata_t dart_file;
    intptr_t handle = _findfirst("*.dart", &dart_file);

    if (handle == -1L)
        return 0;

    _findclose(handle);
    return 1;
}

// SWIFT 
static int has_swift_files(void)
{
    struct _finddata_t swift_file;
    intptr_t handle = _findfirst("*.swift", &swift_file);

    if (handle == -1L)
        return 0;

    _findclose(handle);
    return 1;
}

// PHP
static int has_php_files(void)
{
    struct _finddata_t php_file;
    intptr_t handle = _findfirst("*.php", &php_file);

    if (handle == -1L)
        return 0;

    _findclose(handle);
    return 1;
}

// RUBY 
static int has_ruby_files(void)
{
    struct _finddata_t ruby_file;
    intptr_t handle = _findfirst("*.rb", &ruby_file);

    if (handle == -1L)
        return 0;

    _findclose(handle);
    return 1;
}

ProjectLanguages detect_project(void){
    ProjectLanguages langs = {0};

    if (file_exists("CMakeLists.txt"))
        langs.c = 1;
    if (file_exists("Makefile"))
        langs.c = 1;
    if (has_c_files())
        langs.c = 1;

    if (file_exists("pyproject.toml"))
        langs.python = 1;
    if (file_exists("requirements.txt"))
        langs.python = 1;
    if (file_exists("setup.py"))
        langs.python = 1;
    if (has_py_files())
        langs.python = 1;

    if (file_exists("CMakeLists.txt"))
        langs.c = 1;
    if (file_exists("Makefile"))
        langs.c = 1;
    if (has_cpp_files())
        langs.cpp = 1;

    if (file_exists("pom.xml"))
        langs.java = 1;
    if (file_exists("build.gradle"))
        langs.java = 1;
    if (file_exists("build.gradle.kts"))
        langs.java = 1;
    if (has_java_files())
        langs.java = 1;

    if (file_exists("go.mod"))
        langs.go = 1;
    if (has_go_files())
        langs.go = 1;

    if (file_exists("Cargo.toml"))
        langs.rust = 1;
    if (has_rs_files())
        langs.rust = 1;

    if (has_csproj_files())
        langs.csharp = 1;
    if (has_sln_files())
        langs.csharp = 1;
    if (has_cs_files())
        langs.csharp = 1;

    if (file_exists("pubspec.yaml"))
        langs.dart = 1;
    if (has_dart_files())
        langs.dart = 1;

    if (file_exists("Package.swift"))
        langs.swift = 1;
    if (has_swift_files())
        langs.swift = 1;

    if (file_exists("composer.json"))
        langs.php = 1;
    if (has_php_files())
        langs.php = 1;

    if (file_exists("Gemfile"))
        langs.ruby = 1;
    if (file_exists("Rakefile"))
        langs.ruby = 1;
    if (has_ruby_files())
        langs.ruby = 1;

    return langs;
}
