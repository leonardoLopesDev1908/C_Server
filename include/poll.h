#ifndef POLL_H
#define POLL_H

#include "sockets.h"

#ifdef __linux__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <poll.h>

#elif _WIN32

#include <winsock2.h>

typedef struct {
    socket_t fd;
    short events;
    short revents;
} pollfd

#endif

const char *inet_ntop2(void *addr, char *buf, size_t size);

int get_listener_socket(void);

void add_to_pfds(struct pollfd **pfds, int newfd, int *fd_count, int *fd_size);

void del_from_pfds(struct pollfd pfds[], int i, int *fd_count);

void handle_new_connection(int listener, int *fd_count,
                        int *fd_size, struct pollfd **pfds);

void handle_client_data(int listener, int *fd_count,
                        struct pollfd *pfds, int *pfd_i);

void process_connections(int listener, int *fd_count, 
                        int *fd_size, struct pollfd **pfds);

int start_loop(const char *host, const char *port, int fd_size);

#endif

