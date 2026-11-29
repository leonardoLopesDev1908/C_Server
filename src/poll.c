//The following code was developed by Beejs and is available at:
//https://beej.us/guide/bgnet/pdf/bgnet_usl_c_1.pdf

#include "poll.h"
#include "sockets.h"


#define PORT "9034" // Port we're listening on telnet , the server should detect the discon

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

socket_t get_listener_socket(void)
{
    socket_t listener; // Listening socketdescriptor
    int yes=1; //Forsetsockopt() SO_REUSEADDR,below
    int rv;

    struct addrinfo hints, *ai;

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;
    
    if ((rv = getaddrinfo(NULL, PORT, &hints, &ai)) != 0) {
       fprintf(stderr, "poll server: %s\n", gai_strerror(rv));
       exit(1);
    }

    listener = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
 
    if (listener < 0) {
        printf("[ERROR] socket\n");
        return -1;
    }
        
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int));
    
    if (bind(listener, ai->ai_addr, ai->ai_addrlen) < 0) {
        close(listener);
        printf("[ERROR] bind\n");
        return -1;
    }
    
    if (ai == NULL) {
        return -1;
    }

    freeaddrinfo(ai); // All donewith this

    if (listen(listener, 10) == -1) {
        return -1;
    }

    return listener;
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
    char remoteIP[INET6_ADDRSTRLEN];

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

int start_loop(const char *host, const char *port, int fd_size) {
    socket_t listener;
    int fdcount;

    struct pollfd &pfds = malloc(sizeof(*pfds) * fsize);

    listener = get_listener_socket();

    if(listener == -1) {
        printf("[ERROR] get_listener_socket()\n");
        return 1;
    }
 
    pfds[0].fd = listener;
    pfds[0].events = POLLIN;

    fdcount = 1;

    do {
        int poll_count = poll(pfds, fdcount, -1);

        if(poll_count <= 0){
        
        printf("[WARN] exiting...\n");
            return 1;
        }

        process_connections(listener, &fdcount, &fsize, &pfds);

    } while(true);

    return 0;
}

#endif
