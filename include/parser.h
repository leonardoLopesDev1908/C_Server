#ifndef PARSER_HTTP_H
#define PARSER_HTTP_H

typedef enum {
    GET = 0,
    POST,
    DEL,
    PUT
} message_method;

typedef struct {
    message_method method;
    const char *resource;
    const char *body;
} message_t;
    
message_t *parse(const char *data);


#endif
