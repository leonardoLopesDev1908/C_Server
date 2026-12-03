#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sockets.h"

#include "network_init.h"

#ifdef _WIN32
#define INVALID_SOCKET -1

void close_socket(socket_t s) { closesocket(s); }

int is_invalid(socket_t s) { return s == INVALID_SOCKET; }

#elif __linux__

#include <sys/socket.h>
#include <unistd.h>

void close_socket(socket_t s) { close(s); }

int is_socket_error(socket_t s) { return s == -1; }

#endif


//USAR O BACKLOG DEFINIDO EM server.c
#define BACKLOG 5

socket_t get_listener_socket(const char *host, const char *port, socket_type type) {
    socket_t listener;
    int yes = 1;
    int rv;

    listener = (socket_t)socket(AF_INET, type, 0);

    if(listener == -1){
        printf("[ERROR] socket: %s\n", strerror(listener));
        return -1;
    }

    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if((rv = getaddrinfo(host, port, &hints, &res)) != 0)
    {
        printf("[ERROR] getaddrinfo: %s\n", strerror(rv));
        freeaddrinfo(res);   
        return -1;
    }

    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int));
    
    if((rv = bind(listener, res->ai_addr, res->ai_addrlen)) != 0)
    {
        printf("[ERROR] bind: %s\n", strerror(rv));
        close_socket(listener);
        freeaddrinfo(res);
        return -1;
    };

    if((rv = listen(listener, BACKLOG)) != 0) {
        printf("[ERROR] listen: %s\n", strerror(rv));
        close_socket(listener);
        freeaddrinfo(res);
        return -1;
    }

    return listener;
}
