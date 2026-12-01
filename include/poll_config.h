#ifndef POLL_H
#define POLL_H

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

typedef POLLRDNORM POLLIN

#endif

#include "sockets.h"

typedef struct {
    socket_t fd;
    int fd_size;
} poll_info_t;

const char *inet_ntop2(void *addr, char *buf, size_t size);

void add_to_pfds(struct pollfd **pfds, socket_t newfd, int *fd_count, int *fd_size);

void del_from_pfds(struct pollfd pfds[], int i, int *fd_count);

void handle_new_connection(socket_t listener, int *fd_count,
                        int *fd_size, struct pollfd **pfds);

void handle_client_data(socket_t listener, int *fd_count,
                        struct pollfd *pfds, int *pfd_i);

void process_connections(socket_t listener, int *fd_count, 
                        int *fd_size, struct pollfd **pfds);

void *start_loop(void *args);

#endif
