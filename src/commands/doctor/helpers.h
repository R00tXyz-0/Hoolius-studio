#ifndef HOOLIUS_HELPERS_H
#define HOOLIUS_HELPERS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <io.h>
#include <direct.h>
#define PATH_SEP '\\'
#define access _access
#define popen _popen
#define pclose _pclose
#define snprintf _snprintf
#else
#include <unistd.h>
#include <dirent.h>
#define PATH_SEP '/'
#endif

int  file_exists(const char *path);
int  dir_exists(const char *path);
int  command_exists(const char *cmd);
int  has_extension(const char *ext);
int  has_file_pattern(const char *dirname, const char *pattern);
char *read_file(const char *path);
const char *tool_version(const char *cmd);

#endif
