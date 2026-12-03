//The following code was developed by Beejs and is available at:
//https://beej.us/guide/bgnet/pdf/bgnet_usl_c_1.pdf

#include <stdbool.h>

#include "poll_config.h"
#include "sockets.h"

//Convert socket to IP address string.
//addr: struct sockaddr_in or struct sockaddr_in6

const char *inet_ntop2(void *addr, char *buf, size_t size)
{
    struct sockaddr_storage *sas = addr;
    struct sockaddr_in *sa4;
    struct sockaddr_in6 *sa6;
    void *src;
    switch (sas->ss_family) {
        case AF_INET:
            sa4 = addr;
            src = &(sa4->sin_addr);
            break;
        case AF_INET6:
            sa6 = addr;
            src = &(sa6->sin6_addr);
            break;
        default:
            return NULL;
    }
    return inet_ntop(sas->ss_family, src, buf, size);
}

void add_to_pfds(struct pollfd **pfds, int newfd, int *fd_count, int *fd_size)
{
    if(*fd_count == *fd_size) {
        *fd_size *= 2;
        *pfds = realloc(*pfds, sizeof(**pfds) * (*fd_size));
    }

    (*pfds)[*fd_count].fd = newfd;
    (*pfds)[*fd_count].events = POLLIN; //Checkready-to-read
    (*pfds)[*fd_count].revents = 0;

    (*fd_count)++;
}

void del_from_pfds(struct pollfd pfds[], int i, int *fd_count)
{
    pfds[i] = pfds[*fd_count-1];

    (*fd_count)--;
}

void handle_new_connection(int listener, int *fd_count,
                        int *fd_size, struct pollfd **pfds)
{
    struct sockaddr_storage remoteaddr; //Client address
    socklen_t addrlen;
    int newfd; // Newly accept()edsocket descriptor
    char remoteIP[INET_ADDRSTRLEN];

    addrlen = sizeof remoteaddr;
    newfd = accept(listener, (struct sockaddr *)&remoteaddr, &addrlen);

    if (newfd ==-1) {
        perror("accept");
    } else {
        add_to_pfds(pfds, newfd, fd_count, fd_size);
        printf("poll server: new connection from %s on socket %d\n", inet_ntop2(
                                                                    &remoteaddr, 
                                                                    remoteIP, 
                                                                    sizeof(remoteIP)),
                                                                    newfd
        );
    }
}

void handle_client_data(int listener, int *fd_count,
                        struct pollfd *pfds, int *pfd_i)
{
    char buf[256]; // Bufferforclient data

    int nbytes = recv(pfds[*pfd_i].fd, buf, sizeof buf, 0);

    int sender_fd = pfds[*pfd_i].fd;

    if (nbytes <= 0) { //Goterroror connectionclosedbyclient
        if (nbytes == 0) {
        //Connection closed
        printf("poll server: socket %d hung up\n", sender_fd);
        } else {
            perror("recv");
        }

        close(pfds[*pfd_i].fd); //Bye!

        del_from_pfds(pfds, *pfd_i, fd_count);

        (*pfd_i)--;
    } else { //We got some good data from a client
        printf("poll server: recv from fd %d: %.*s", sender_fd, nbytes, buf);
        
        for(int j = 0; j < *fd_count; j++) {
            int dest_fd = pfds[j].fd;
            if (dest_fd != listener && dest_fd != sender_fd) {
                if (send(dest_fd, buf, nbytes, 0) ==-1) {
                    perror("send");
                }
            }
        }
    }
}

void process_connections(int listener, int *fd_count, int *fd_size,
                            struct pollfd **pfds)
{
    for(int i = 0; i < *fd_count; i++) {
        if ((*pfds)[i].revents & (POLLIN | POLLHUP)) {
            if ((*pfds)[i].fd == listener) {
                handle_new_connection(listener, fd_count, fd_size, pfds);
            } else {
                handle_client_data(listener, fd_count, *pfds, &i);
            }
        }
    }
}

int start_loop(void *args) {
    poll_info_t *infos = (poll_info_t*)args;
    int fdcount;
    
    struct pollfd *pfds = (struct pollfd*)malloc(sizeof(*pfds) * infos->fd_size);
 
    pfds[0].fd = (int)infos->fd;
    pfds[0].events = POLLIN;

    fdcount = 1;

    int poll_count;
    
    do {
#ifdef __linux__
        poll_count = poll(pfds, fdcount, -1);

#elifdef _WIN32
        poll_count = WSAPoll(pfds, fdcount, -1);
#endif

        if(poll_count <= 0){
            printf("[WARN] exiting...\n");
            return 1;
        }

        process_connections((int)infos->fd, &fdcount, &(infos->fd_size), &pfds);

    } while(true);

    return 0;
}

