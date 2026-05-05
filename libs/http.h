#ifndef LIBS_HTTP_H_
#define LIBS_HTTP_H_

#include <stdint.h>
#include <stdlib.h>

typedef struct HTTPreq {
    char method[16];
    char path[2048];
    char proto[16];
    uint8_t state;
    size_t index;
} HTTPreq;

typedef struct HTTP HTTP;

HTTP *new_http(char *address);
void free_http(HTTP *http);

void handle_http(HTTP *http, char *path, void(*)(int, HTTPreq*));
int8_t listen_http(HTTP *http);

void parsehtml_http(int conn, char *filename);

#endif