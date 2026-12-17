#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if __linux__

#include <sys/types.h>
#include <netdb.h>

#elif _WIN32

#include <WinSock2.h>
#include <ws2tcpip.h>
#include <Windows.h>

#endif

#include "network_init.h"
#include "parser.h"
#include "poll_config.h"
#include "server.h"
#include "system_info.h"

#define BACKLOG 10
#define BUFFER_SIZE 4096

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
  
    //long max_threads = get_max_threads();
    //server->tp = t_pool_init(max_threads);
    //server->parser = parser_init();i

    server->logs = init_log_system();
    if(server->logs == NULL){
        log_error("init_log", NULL);
        return NULL;
    }

    log_server_init(address, port, server->logs);
    
    return server;
}

int new_data_cb(poll_info_t *infos, socket_t client_fd) {
    char buffer[BUFFER_SIZE];
    size_t bytes;

    bytes = recv(client_fd, buffer, BUFFER_SIZE, 0);

    if(bytes <= 0){
        printf("[LOG] ending connection with socket %d\n", client_fd); 
        del_from_pfds(*(infos->poll), client_fd, &(infos->fd_count));
        return 0;
    }

    message_t* msg = parse(buffer);


    switch(msg->method){
        case GET:
            
            break;
        case POST:
            break;
        case DEL:
            break;
        case PUT:
            break;
        default:
            log_warn("Unknown message method", infos->logs);
            break;
    };
    
    log_new_message(buffer, client_fd, infos->logs); 
    
    size_t sent = 0;
    while(sent < bytes) { 
        size_t n = send(client_fd, buffer, bytes, 0);
        
        if(n < 0) {
            log_error(strerror(n), NULL);
            return -1;
        } else if(n == 0){
            return -1;
        }

        sent += n;
    }

    return 0;
}


int new_client_cb(poll_info_t *infos){
    struct sockaddr_storage remoteaddr;
    socklen_t addrlen = sizeof(remoteaddr);
    socket_t newfd = accept(infos->fd, (struct sockaddr *)&remoteaddr, &addrlen);

    if (newfd < 0) {
        perror("accept");
        return -1;
    }

    if (remoteaddr.ss_family != AF_INET) {
        log_error("Only IPv4 addresses are accepted for now", infos->logs);
        close_socket(newfd);
        return -1;
    }

    char remote_ip[INET_ADDRSTRLEN];
    struct sockaddr_in *addr4 = (struct sockaddr_in *)&remoteaddr;

    if (inet_ntop(AF_INET, &addr4->sin_addr, remote_ip, sizeof(remote_ip)) == NULL) {
        perror("inet_ntop");
        close_socket(newfd);
        return -1;
    }

    printf("poll server: new connection from %s on socket %d\n", remote_ip, newfd);  
   
    add_to_pfds(infos->poll, newfd, &(infos->fd_count), &(infos->fd_size));

    //maybe use the tpool to asynchronously register logs
    log_new_connection(remote_ip, infos->logs); 

    return 0;
}

int server_loop(server_t *server, int fd_size, int timeout) {

    poll_info_t *infos = (poll_info_t*)malloc(sizeof(poll_info_t));

    infos->fd = server->socket;
    infos->fd_size = fd_size;
    infos->timeout = timeout;
    infos->logs = server->logs;
    return start_loop((void*)infos, new_data_cb, new_client_cb);
}

void server_destroy(server_t *server)
{
    log_warn("Entered server_destroy", server->logs);
    close_socket(server->socket);
    
    if(server->logs != NULL){
        close_log_system(server->logs);
        log_warn("Log system closed", server->logs);
    }

    if(server->tp != NULL) {
        log_warn("Destroying threadpool", server->logs);
        t_pool_destroy(server->tp);
        log_warn("Threadpool destroyed", server->logs);
    }
        
    platform_cleanup();

    //free(server->parser);

    pthread_mutex_lock(server->lock);
    server->stop = 1;
    pthread_mutex_unlock(server->lock);
 
    pthread_cancel(server->thread);

    pthread_mutex_destroy(server->lock);
    free(server);
    log_warn("Leaving server_destroy", NULL);
}

