//The following code was developed by Beejs and is available at:
//https://beej.us/guide/bgnet/pdf/bgnet_usl_c_1.pdf

#include <pthread.h>
#include <signal.h>
#include <stdbool.h>
#include <string.h>

#include "log.h"
#include "poll_config.h"
#include "sockets.h"

volatile sig_atomic_t running = 1;

static void handle_sigint(int signum) {
    running = 0;  
}

void add_to_pfds(struct pollfd **pfds, socket_t newfd, int *fd_count, int *fd_size) {
    if(*fd_count == *fd_size){
        log_error("[ERROR] pollfd is currently full\n", NULL);
        return;
    }

    (*pfds)[*fd_count].fd = newfd;
    (*pfds)[*fd_count].events = POLLIN;

    (*fd_count)++;
}

void del_from_pfds(struct pollfd pfds[], socket_t client_fd, int *fd_count) {
    if(*fd_count == 0){
        log_error("[ERROR] pollfd is empty\n", NULL);
        return;
    }
        
    for(int i = 0; i < *fd_count; i++){

        if(pfds[i].fd == client_fd){
            for(int j = i; j < *fd_count; j++){
                pfds[j] = pfds[j + 1];
            }
        }
    }

    (*fd_count)--;
}

int start_loop(void *args, on_data_receive data_cb, on_new_client client_cb) {
    poll_info_t *infos = (poll_info_t*)args;
    
    struct pollfd *pfds = (struct pollfd*)malloc(sizeof(*pfds) * infos->fd_size);

    pfds[0].fd = (int)infos->fd;
    pfds[0].events = POLLIN;
    
    infos->poll = &pfds;

    int *fd_count = &(infos->fd_count);
    *fd_count = 1;


    int poll_count;
    
    signal(SIGINT, handle_sigint);
        
    while(running) {
#ifdef __linux__
        
        poll_count = poll(pfds, *fd_count, infos->timeout);

#elifdef _WIN32
        
        poll_count = WSAPoll(pfds, *fd_count, infos->timeout);

#endif
        if(poll_count == 0){
            log_warn("poll count == 0", infos->logs);
            free(args);
            free(pfds);
            return 0;
        } else if(poll_count < 0){
            log_error(strerror(poll_count), infos->logs);
            free(args);
            free(pfds);
            return -1;
        }

        for(int i = 0; i < *fd_count; i++) {
            if (pfds[i].revents & (POLLIN | POLLHUP)) {
                socket_t curr_fd = pfds[i].fd;

                if (curr_fd == infos->fd) {
                    client_cb(infos);
                } else {
                    data_cb(infos, curr_fd);
                }
            }
        }
    }

    free(args);
    free(pfds);

    return 0;
}
