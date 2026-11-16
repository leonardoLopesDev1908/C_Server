#include <stdio.h>

#include "server.h"

#define HOST "127.0.0.1"
#define PORT "6767"

int main(){
    
    printf("Hello, world!\n");
    server_t *server = server_init(1, HOST, PORT);
        
    if(server != NULL)
    {
        printf("Server running on %s:%s\n", HOST, PORT);
    } else {
        printf("[ERROR] error on server init\n");
    }
    
    return 0;
}
