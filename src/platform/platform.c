#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <dirent.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <unistd.h>
#include <sys/types.h>
#endif

#include "platform.h"

int platform_path_exists(const char *path)
{
    struct stat st;
    return stat(path, &st) == 0;
}

int platform_is_dir(const char *path)
{
    struct stat st;
    if (stat(path, &st) != 0)
        return 0;
    if ((st.st_mode & S_IFMT) == S_IFDIR)
        return 1;
    return 0;
}

int platform_create_dir(const char *path)
{
#ifdef _WIN32
    int result = _mkdir(path);
#else
    int result = mkdir(path, 0755);
#endif
    return result == 0 ? 0 : -1;
}

static int match_pattern(const char *pattern, const char *name)
{
    if (*pattern == '\0')
        return *name == '\0';
    if (*pattern == '*')
        return match_pattern(pattern + 1, name) ||
               (*name != '\0' && match_pattern(pattern, name + 1));
    if (*pattern == '?' || *pattern == *name)
        return *name != '\0' && match_pattern(pattern + 1, name + 1);
    return 0;
}

int platform_dir_has_match(const char *dirname, const char *pattern)
{
    DIR *d = opendir(dirname);
    if (!d)
        return 0;

    struct dirent *entry;
    while ((entry = readdir(d)) != NULL)
    {
        if (entry->d_name[0] == '\0' ||
            strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0)
            continue;
        if (match_pattern(pattern, entry->d_name))
        {
            closedir(d);
            return 1;
        }
    }
    closedir(d);
    return 0;
}