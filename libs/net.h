#ifndef LIBS_NET_H_
#define LIBS_NET_H_

#include <stddef.h> 

int listen_net(char *address);
int accept_net(int listener);

int connect_net(char *address);
int close_net(int conn);

int send_net(int conn, char *buffer, size_t size);
int recv_net(int conn, char *buffer, size_t size);

#endif 