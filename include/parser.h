#ifndef PARSER_HTTP_H
#define PARSER_HTTP_H

typedef enum {
    GET = 0,
    POST,
    DELETE,
    PUT
} message_method;

typedef struct {
    message_method method;
    const char *first_line;
    const char *body;
} message_t;

typedef struct {  

} parser_t;

parser_t parser_init();
message_t *parse(const char *data);

#endif
