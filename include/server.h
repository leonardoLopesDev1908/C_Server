#ifndef SERVER_H
#define SERVER_H

#include <pthread.h>

#include "log.h"
#include "parser.h"
#include "poll_config.h"
#include "sockets.h"
#include "threadpool.h"

typedef struct {
    socket_t socket;
    t_pool *tp;
    log_info_t *logs;

    int stop;
    int client_count;

    pthread_t thread;
    pthread_mutex_t *lock;
} server_t;

server_t *server_init(const char* address, const char *port);
int new_data_cb(poll_info_t *infos, socket_t client_fd);
int new_client_cb(poll_info_t *infos);
int server_loop(server_t *server, int fd_size, int timeout);
void server_destroy(server_t *server);

#endif
