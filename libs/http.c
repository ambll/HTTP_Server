#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include "http.h"
#include "net.h"

#define METHOD_SIZE 16
#define PATH_SIZE 2048
#define PROTO_SIZE 16

typedef struct {
    char *path;
    void(*handle)(int, HTTPreq*);
} Route;

typedef struct HTTP {
    char *host;
    int32_t len;
    int32_t cap;
    Route *routes;
} HTTP;

static HTTPreq _new_request(void);
static void _parse_request(HTTPreq *request, char *buffer, size_t size);
static int8_t _switch_http(HTTP *http, int conn, HTTPreq *request);
static void _null_request(HTTPreq *request);
static void _page404_http(int conn);
static int get_parent_path(const char *path, char* buffer);
static int find_route(HTTP *http, const char *path);

HTTP *new_http(char *address) {
    HTTP *http = (HTTP*)malloc(sizeof(HTTP));
    http->cap = 1000;
    http->len = 0;
    http->host = (char*)malloc(sizeof(char) * strlen(address) + 1);
    strcpy(http->host,address);
    http->routes = (Route*)malloc(http->cap * sizeof(Route));
    return http;
}

void free_http(HTTP *http) {
    free(http->host);
    free(http->routes);
    free(http);
}

void handle_http(HTTP *http, char *path, void(*handle)(int, HTTPreq*)) {
    if(http->len == http->cap) {
        http->cap <<= 1;
        http->routes = (Route*)realloc(http->routes, http->cap * sizeof(Route));
    }
    http->routes[http->len].path = path; 
    http->routes[http->len].handle = handle; 
    http->len++;
}

int8_t listen_http(HTTP *http) {
    int listener = listen_net(http->host);
    if(listener < 0) {
        return 1;
    }
    while(1) {
        int conn = accept_net(listener);
        if(conn < 0) {
            continue;
        }
        HTTPreq req = _new_request();
        while(1) {
            char buffer[BUFSIZ] = {0};
            int n = recv_net(conn, buffer, BUFSIZ);
            if(n < 0) {
                break;
            }
            _parse_request(&req, buffer, n);
            if (n != BUFSIZ) {
                break;
            }
        }
        _switch_http(http, conn, &req);
        close_net(conn);
    }
    close_net(listener);
    return 0;
}

void parsehtml_http(int conn, char *filename) {
    char buffer[BUFSIZ] = "HTTP/1.1 200 OK\nContent-type: text/html\n\n";
    size_t readsize = strlen(buffer);
    send_net(conn, buffer, readsize);
    FILE *file = fopen(filename, "r");
    if(file == NULL) {
        return;
    }
    while((readsize = fread(buffer, sizeof(char), BUFSIZ, file)) != 0) {
        send_net(conn, buffer, readsize);
    }
    fclose(file);
}

static HTTPreq _new_request(void) {
    return (HTTPreq) {
        .method = {0},
        .path = {0},
        .proto = {0},
        .state = 0,
        .index = 0, 
    };
}

static void _parse_request(HTTPreq *request, char *buffer, size_t size) {
    printf("%s\n", buffer); // для наглядности полученного запроса
    for(size_t i = 0; i < size; i++) {
        switch(request->state) {
            case 0:
                if(buffer[i] == ' ' || request->index == METHOD_SIZE-1) {
                    request->method[request->index] = '\0';
                    _null_request(request);
                    continue;
                }
                request->method[request->index] = buffer[i];
                break;
            case 1:
                if(buffer[i] == ' ' || request->index == PATH_SIZE-1) {
                    request->path[request->index] = '\0';
                    _null_request(request);
                    continue;
                }
                request->path[request->index] = buffer[i];
                break;
            case 2:
                if(buffer[i] == '\n' || request->index == PROTO_SIZE-1) {
                    request->proto[request->index] = '\0';
                    _null_request(request);
                    continue;
                }
                request->proto[request->index] = buffer[i];
                break;
            default:
                return;

        }
        request->index++;
    } 
}

static void _null_request(HTTPreq *request) {
    request->state += 1;
    request->index = 0;
}

static int8_t _switch_http(HTTP *http, int conn, HTTPreq *request) {
    int index = find_route(http, request->path);
    if(index < 0){
        char buffer[PATH_SIZE];
        if(get_parent_path(request->path, buffer)) {
            _page404_http(conn);
            return 1;
        }
        index = find_route(http, buffer);
        if(index < 0) {
            _page404_http(conn);
            return 2;
        }
        http->routes[index].handle(conn, request); 
        return 0;
    }
    http->routes[index].handle(conn, request); 
    return 0;
}

static int get_parent_path(const char *path, char* buffer) {
    strcpy(buffer, path);
    int32_t index = strlen(path);
    if(index == 0) {
        return 1;
    }
    index--;
    buffer[index] = '\0';
    for(; index > 0 && buffer[index] != '/'; index--) {
        buffer[index] = '\0';
    }
    if (index == 0) {
        return 1;
    }
    buffer[index] = '\0';
    
    return 0;
}

static int find_route(HTTP *http, const char *path) {
    for(size_t i = 0; i < http->len; i++) {
        if(strcmp(http->routes[i].path, path) == 0) {
            return i;
        }
    }
    return -1;
}

static void _page404_http(int conn) {
    char *header = "HTTP/1.1 404 Not Found\n\nnot found";
    size_t headsize = strlen(header);
    send_net(conn, header, headsize);
}