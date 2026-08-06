#ifndef HOOLIUS_HTTP_H
#define HOOLIUS_HTTP_H

/* Performs an HTTPS POST of `body` to `url` and returns the raw response
 * body as a newly allocated, NUL-terminated string. The caller must free()
 * the result. Returns NULL on any failure.
 */
char *http_post_json(const char *url, const char *body);

#endif