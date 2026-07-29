#ifndef HOOLIUS_ENV_H
#define HOOLIUS_ENV_H

#include "detector.h"

int  command_exists(const char *cmd);
int  file_exists(const char *path);
int  directory_exists(const char *path);

void check_c_env(void);
void check_cpp_env(void);
void check_rust_env(void);
void check_go_env(void);
void check_python_env(void);
void check_node_env(void);
void check_java_env(void);
void check_csharp_env(void);
void check_ruby_env(void);
void check_php_env(void);
void check_dart_env(void);
void check_flutter_env(void);
void check_swift_env(void);
void check_zig_env(void);
void check_lua_env(void);

void check_environment(ProjectLanguages langs);

#endif
