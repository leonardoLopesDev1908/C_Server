#ifndef SOCKETS_H
#define SOCKETS_H

#include "network_init.h"

#ifdef _WIN32

#include <WinSock2.h>
#include <ws2tcpip.h>
#include <Windows.h>

typedef SOCKET socket_t;
#define INVALID_S INVALID_SOCKET

#elif __linux__

typedef int socket_t;
#define INVALID_S -1

#endif

void close_socket(socket_t s);

int is_invalid(socket_t s);

int is_socket_error(socket_t s);

typedef enum {
    TCP = 1,
    UDP = 2
} socket_type;

socket_t get_listener_socket(const char *host, const char *port, socket_type type);

#endif
