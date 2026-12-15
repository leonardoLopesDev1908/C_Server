#ifndef REPOSITORY_H
#define REPOSITORY_H

const char *get_data(const char *resource);
const char *post_data(const char *body);
const char *delete_data(const char *resource);
const char *put_data(const char *resource, const char *new_resource);

#endif
