#ifndef HOOLIUS_PLATFORM_H
#define HOOLIUS_PLATFORM_H

int platform_path_exists(const char *path);
int platform_is_dir(const char *path);
int platform_create_dir(const char *path);
int platform_dir_has_match(const char *dirname, const char *pattern);

#endif
