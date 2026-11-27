#include <stdio.h>
#include <sys/types.h>
#ifndef INPUT_H
#define INPUT_H
int read_line(char **buf, size_t *cap, size_t *len, FILE *fp);
int get_script_fd(const char *script_name);
off_t script_size(int fd);
#endif /* INPUT_H */