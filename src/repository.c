#include <stdlib.h>

#include "linked_list.h"

const char *get_data(const char *resource){
    list_t *list = list_t_load_file(resource[1]);

}

const char *post_data(const char *body) {

}

const char *delete_data(const char *resource) {
    list_t *list = list_t_load_file(resource[1]);
}


const char *put_data(const char *resource, const char *new_resource) {
}
