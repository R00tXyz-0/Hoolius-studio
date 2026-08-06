#include "helpers.h"

#ifdef _WIN32
FILE *_popen(const char *command, const char *type);
int _pclose(FILE *stream);
#endif

int file_exists(const char *path)
{
    return platform_path_exists(path);
}

int dir_exists(const char *path)
{
    return platform_is_dir(path);
}

int command_exists(const char *cmd)
{
    char buf[1024];
#ifdef _WIN32
    snprintf(buf, sizeof(buf), "where %s >nul 2>nul", cmd);
#else
    snprintf(buf, sizeof(buf), "which %s >/dev/null 2>&1", cmd);
#endif
    return system(buf) == 0;
}

int has_extension(const char *ext)
{
    return has_file_pattern(".", ext);
}

int has_file_pattern(const char *dirname, const char *pattern)
{
    return platform_dir_has_match(dirname, pattern);
}

char *read_file(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;

    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *content = (char *)malloc((size_t)len + 1);
    if (!content) { fclose(f); return NULL; }

    fread(content, 1, (size_t)len, f);
    content[len] = '\0';
    fclose(f);
    return content;
}

const char *tool_version(const char *cmd)
{
    static char ver[32];
    char line[1024];

#ifdef _WIN32
    snprintf(line, sizeof(line), "%s --version 2>nul", cmd);
#else
    snprintf(line, sizeof(line), "%s --version 2>/dev/null", cmd);
#endif
    FILE *f = POPEN(line, "r");
    if (!f) return "";

    if (!fgets(line, sizeof(line), f))
    {
        PCLOSE(f);
        return "";
    }
    PCLOSE(f);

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
