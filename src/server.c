#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <netdb.h>

#include "server.h"
#include "system_info.h"

#define BACKLOG 10

#if 0
static void *server_loop(void *args)
{
    printf("[WARN] Entered server_loop\n");
  session_info_t *session = (session_info_t*)args;
  {
    pthread_mutex_lock(session->server->lock);
    if(session->server->stop){
      printf("Server stopping...\n");
      pthread_mutex_unlock(session->server->lock);
      return NULL;
    }
    pthread_mutex_unlock(session->server->lock);
    
    int client_socket;

    if((client_socket = accept(
                               session->server->socket,
                               session->addr->ai_addr,
                               NULL)) != 0);
    {
      printf("[ERROR] accept connection\n");
      return NULL;
    }

    t_work_t *new_session = (t_work_t*)malloc(sizeof(t_work_t));

    new_session->arg = &client_socket;
    //new_session->func(session_stream);
    new_session->next = NULL;

    t_pool_add_work(session->server->tp, new_session);    
  } while(listen(session->server->socket, BACKLOG) == 0);
 
  printf("[WARN] Left server_loop while loop\n");  
  
    return NULL;    
}
#endif

//https://beej.us/guide/bgnet/
server_t *server_init(const char *address, const char *port)
{

  int rv;
  if((rv = platform_init()) != 0){
    printf("[ERROR] platform_init: %s\n", strerror(rv));
    return NULL;
  }
  
  server_t *server = (server_t*)malloc(sizeof(server_t));
  memset(server, 0, sizeof(server_t));
  
  server->socket = get_listener_socket(address, port, 1);
  
  long max_threads = get_max_threads();
  server->tp = t_pool_init(max_threads);
//server->parser = parser_init();i

  return server;
}

int server_loop(server_t *server, int fd_size, int timeout) {

    poll_info_t *infos = (poll_info_t*)malloc(sizeof(poll_info_t));

    infos->fd = server->socket;
    infos->fd_size = fd_size;
    infos->timeout = timeout;

    return start_loop((void*)infos);
}

void server_destroy(server_t *server)
{
    close_socket(server->socket);
    t_pool_destroy(server->tp);
    platform_cleanup();

    //free(server->parser);
    free(server->tp);

    pthread_mutex_lock(server->lock);
    server->stop = 1;
    pthread_mutex_unlock(server->lock);
    
    free(server);
    printf("Server down\n");
}

