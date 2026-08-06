#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "http.h"

#ifdef _WIN32
#include <windows.h>
#include <wininet.h>

/* Splits an absolute https URL into its host, service and port so they can be
 * handed to the WinINet API. Writes into the provided buffers.
 */
static void split_url(const char *url, char *host, size_t hostsz,
                      char *path, size_t pathsz, INTERNET_PORT *port)
{
    int secure = 0;
    const char *p = url;

    if (strncmp(p, "https://", 8) == 0) { secure = 1; p += 8; }
    else if (strncmp(p, "http://", 7) == 0) { p += 7; }

    const char *host_start = p;
    const char *url_end    = host_start + strlen(host_start);
    const char *colon      = strchr(host_start, ':');
    const char *slash      = strchr(host_start, '/');
    const char *host_end   = url_end;

    if (colon && (!slash || colon < slash))
        host_end = colon;
    else if (slash)
        host_end = slash;

    size_t len = (size_t)(host_end - host_start);
    if (len >= hostsz) len = hostsz - 1;
    memcpy(host, host_start, len);
    host[len] = '\0';

    if (colon && (!slash || colon < slash))
        *port = (INTERNET_PORT)atoi(colon + 1);
    else
        *port = secure ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT;

    if (slash)
        snprintf(path, pathsz, "%s", slash);
}

/* Reads the entire response body of a request into a new string. */
static char *read_response(HINTERNET h)
{
    char  chunk[8192];
    DWORD got    = 0;
    size_t total = 0;
    char *result = NULL;

    while (InternetReadFile(h, chunk, sizeof(chunk), &got) && got > 0)
    {
        char *tmp = (char *)realloc(result, total + got + 1);
        if (!tmp) { free(result); return NULL; }
        result = tmp;
        memcpy(result + total, chunk, got);
        total += got;
    }
    if (result)
        result[total] = '\0';
    return result;
}

char *http_post_json(const char *url, const char *body)
{
    char host[1024];
    char path[2048];
    INTERNET_PORT port;
    HINTERNET hNet = NULL, hConn = NULL, hReq = NULL;
    char *result = NULL;

    if (!url || !body)
        return NULL;

    split_url(url, host, sizeof(host), path, sizeof(path), &port);

    hNet = InternetOpenA("Hoolius-CLI", INTERNET_OPEN_TYPE_PRECONFIG,
                         NULL, NULL, 0);
    if (!hNet)
        return NULL;

    hConn = InternetConnectA(hNet, host, port, NULL, NULL,
                            INTERNET_SERVICE_HTTP, 0, 0);
    if (!hConn)
        goto cleanup;

    {
        DWORD flags = INTERNET_FLAG_RELOAD;
        if (port == INTERNET_DEFAULT_HTTPS_PORT)
            flags |= INTERNET_FLAG_SECURE;

        hReq = HttpOpenRequestA(hConn, "POST", path, "HTTP/1.1",
                                NULL, NULL, flags, 0);
        if (!hReq)
            goto cleanup;

        if (!HttpSendRequestA(hReq, "Content-Type: application/json\r\n",
                              (DWORD)-1L, (void *)body, (DWORD)strlen(body)))
            goto cleanup;

        result = read_response(hReq);
    }

cleanup:
    if (hReq) InternetCloseHandle(hReq);
    if (hConn) InternetCloseHandle(hConn);
    if (hNet) InternetCloseHandle(hNet);
    return result;
}

#else

char *http_post_json(const char *url, const char *body)
{
    (void)url;
    (void)body;
    return NULL;
}

#endif