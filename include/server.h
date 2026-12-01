#ifndef SERVER_H
#define SERVER_H

#include <pthread.h>

#include "parser.h"
#include "poll_config.h"
#include "sockets.h"
#include "threadpool.h"

typedef struct {
    socket_t socket;
    t_pool *tp;
    parser_t *parser;
    //session_q *sessions; ?? 

    int stop;
    int client_count;

    pthread_t thread;
    pthread_mutex_t *lock;
} server_t;

server_t *server_init(const char* address, const char *port);
int server_loop(server_t *server, int fd_size, int timeout);
void server_destroy(server_t *server);

#endif
