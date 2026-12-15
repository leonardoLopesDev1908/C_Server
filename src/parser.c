#include <stdlib.h>
#include <string.h>

#include "parser.h"

message_t *parse(const char *data) {    
    message_t *message = (message_t*)malloc(sizeof(message_t));

    //get method
    char method[8];    
    
    int i;
    for(i = 0; data[i] != ' '; i++){
        method[i] = data[i];
    }
    method[i] = '\0';

    data += i + 1;
    
    if(strcmp(method, "GET") == 0) message->method = GET;
    else if(strcmp(method, "DELETE") == 0) message->method = DEL;
    else if(strcmp(method, "PUT") == 0) message->method = PUT;
    else if(strcmp(method, "POST") == 0) message->method = POST;
        
    //get resource
    
    size_t end_rec = strcspn(data, " HTTP");
    
    char *url = (char*)malloc(sizeof(end_rec) + 1);
    strncpy(url, data, end_rec);

    data += end_rec;
    message->resource = url;
        
    //get body
    message->body = strstr(data, "\r\n\r\n");
    message->body += 4;

    return message;
}
    
