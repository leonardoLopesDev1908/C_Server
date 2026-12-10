#ifndef LOG_H
#define LOG_H

#include <stdio.h>
#include <time.h>

#include "sockets.h"

typedef struct {
   FILE *log_file;
   struct tm *tm_t;
   time_t current_time;
} log_info_t;

log_info_t* init_log_system();
void log_server_init(const char *host, const char *port, log_info_t *logs);
void log_new_connection(const char *address, log_info_t *logs);
void log_new_message(const char *buffer, socket_t client, log_info_t *logs);
void log_error(const char *message, log_info_t *logs);
void log_warn(const char *message, log_info_t *logs);
//void check_data(...) to see if a new day has began (00:00)
void log_server_close(log_info_t *logs);
void close_log_system(log_info_t *logs);

#endif
