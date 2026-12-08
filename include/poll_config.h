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

#include <WinSock2.h>
#include <Windows.h>
#include <ws2tcpip.h>

#endif

#include "log.h"
#include "sockets.h"

typedef struct {
    socket_t fd;
    int fd_size;
    int fd_count;
    int timeout;
    struct pollfd **poll;
    log_info_t *logs;
} poll_info_t;

typedef int (*on_data_receive)(poll_info_t *infos, socket_t client_fd);

typedef int (*on_new_client)(poll_info_t *infos);

void add_to_pfds(struct pollfd **pfds, socket_t newfd, int *fd_count, int *fd_size);

void del_from_pfds(struct pollfd pfds[], socket_t i, int *fd_count);

int start_loop(void *args, on_data_receive data_cb, on_new_client client_cb);

#endif
