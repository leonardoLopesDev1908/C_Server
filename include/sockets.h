#ifndef SOCKETS_H
#define SOCKETS_H

#include "network_init.h"

#ifdef _WIN32
typedef SOCKET socket_t;

#elif __linux__

typedef int socket_t;

#endif

void close_socket(socket_t s);

int is_invalid(socket_t s);

int is_socket_error(socket_t s);

#endif
