#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"

static const char *method_to_string(message_method method){
    switch(method){
        case GET: return "GET";
        case DEL: return "DEL";
        case PUT: return "PUT";
        case POST: return "POST";
        default: return "UNKNOWN";
    }
}

message_t *parse(const char *data) {    
    message_t *message = (message_t*)malloc(sizeof(message_t));

    printf("Data received: %s\n", data);

    //get method
    size_t first_space = strcspn(data, " "); 
    char *method = (char*)malloc(first_space + 1);
    strncpy(method, data, first_space);
    method[first_space] = '\0';
        
    data += first_space + 1;

    printf("method: %s\n", method);
    printf("method.length: %d\n", strlen(method));
    printf("method == GET? %d\n", strcmp(method, "GET"));

    if(strcmp(method, "GET") == 0) message->method = GET;
    else if(strcmp(method, "DELETE") == 0) message->method = DEL;
    else if(strcmp(method, "PUT") == 0) message->method = PUT;
    else if(strcmp(method, "POST") == 0) message->method = POST;
       
    //get resource
    size_t end_rec = strcspn(data, " HTTP");
    
    char *url = (char*)malloc(end_rec + 1);
    strncpy(url, data, end_rec);
    url[end_rec] = '\0';

    data += end_rec;
    message->resource = url;
        
    //get body
    if(message->method == POST){
        message->body = strstr(data, "\r\n\r\n");   
        message->body += 4;
    } else {
        message->body = "{}";
    }

    printf("Method: %s\nResource: %s\nBody: %s\n", 
            method_to_string(message->method), 
            message->resource, 
            message->body
    );
    
    return message;
}
    
