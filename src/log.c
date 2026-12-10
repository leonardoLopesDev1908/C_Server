#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "log.h"

static const char *now(time_t current_time){
    time(&current_time);
    char *time_str = ctime(&current_time);
    
    time_str[strcspn(time_str, "\n")] = '\0';

    return time_str;
}

log_info_t *init_log_system() {
    time_t current_time;
    time(&current_time);

    struct tm *tm_t = gmtime(&current_time);
        
    char path[256];
    char day_str[128];

    if(strftime(day_str, sizeof(day_str), "%F", tm_t) == 0){
        log_error("strftime", NULL);
        return NULL;
    }

    if(snprintf(path, sizeof(path), "%s/logs/%s.txt", ROOT_DIR, day_str) < 0){
        log_error("snprintf", NULL);
        return NULL;
    }
    
    FILE *file = fopen(path, "a");
    
    if(file == NULL){
        log_error("open file", NULL);
        perror("fopen");
        return NULL;
    }

    log_info_t *logs = (log_info_t*)malloc(sizeof(log_info_t));

    logs->log_file = file;
    logs->tm_t = tm_t;
    logs->current_time = current_time;

    return logs;
}
    
void log_server_init(const char *host, const char *port, log_info_t *logs) {
    fprintf(logs->log_file, "%s: Server started on %s:%s\n", now(logs->current_time), host, port);
    fflush(logs->log_file);
}

void log_new_connection(const char *address, log_info_t *logs) {
    fprintf(logs->log_file, "%s: New connection from remote %s\n", now(logs->current_time), address);
}

void log_new_message(const char *buffer, socket_t client, log_info_t *logs) {
    fprintf(logs->log_file, "%s: New message from socket %d\n", now(logs->current_time), client);
}

void log_error(const char *message, log_info_t *logs) {
    if(logs == NULL){
        printf("[ERROR] %s\n", message);
    } else {
        const char *time_str = now(logs->current_time);
        printf("[ERROR] %s: %s\n", time_str, message);
        fprintf(logs->log_file, "[ERROR] %s: %s\n", time_str, message);
    }
}

void log_warn(const char *message, log_info_t *logs) {
    if(logs == NULL){
        printf("[WARN] %s\n", message);
    } else {
        const char *time_str = now(logs->current_time);
        printf("[WARN] %s: %s\n", time_str, message);
        fprintf(logs->log_file, "[WARN] %s: %s\n", time_str, message);
    }
}

void log_server_close(log_info_t *logs){
    fprintf(logs->log_file, "%s: Server ended\n", now(logs->current_time));
    fflush(logs->log_file);
}

void close_log_system(log_info_t *logs){
    if(logs == NULL) {
        return;
    }
    if(logs->log_file != NULL){
        
        fclose(logs->log_file);
    }
    free(logs);
}
