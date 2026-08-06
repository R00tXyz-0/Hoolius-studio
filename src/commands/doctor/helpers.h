#ifndef HOOLIUS_HELPERS_H
#define HOOLIUS_HELPERS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../platform/platform.h"

#ifdef _WIN32
#define POPEN  _popen
#define PCLOSE _pclose
#define snprintf _snprintf
#else
#define POPEN  popen
#define PCLOSE pclose
#endif

int  file_exists(const char *path);
int  dir_exists(const char *path);
int  command_exists(const char *cmd);
int  has_extension(const char *ext);
int  has_file_pattern(const char *dirname, const char *pattern);
char *read_file(const char *path);
const char *tool_version(const char *cmd);

#endif
