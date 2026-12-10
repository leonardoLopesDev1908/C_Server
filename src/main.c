#include <stdio.h>

#include "server.h"

#define HOST "127.0.0.1"
#define PORT "6767"
#define MAX_CONNECTIONS 5
#define TIMEOUT 10000 //in milliseconds

int main(){
    server_t *server = server_init(HOST, PORT);
        
    if(server != NULL)
    {
        printf("Server running on %s:%s\n", HOST, PORT);
        if(server_loop(server, MAX_CONNECTIONS, TIMEOUT) != 0){
            printf("[ERROR] server_loop\n");
            server_destroy(server);
            return 1;
        }
    } else {
        printf("[ERROR] error on server init\n");
    }

    server_destroy(server);
    
    return 0;
}
