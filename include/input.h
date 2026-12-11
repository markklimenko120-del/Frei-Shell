#include <stdio.h>
#include <sys/types.h>
#include "utils.h"
#ifndef INPUT_H
#define INPUT_H
int read_line(string *buf, size_t *cap, size_t *len, FILE *fp);
int open_script(c_string script_name);
FILE * fdopen_script(int fd);
off_t script_size(int fd);
int interactive_mode(string *buf);
int non_interactive_mode(string *buf, c_string script_name);
#endif /* INPUT_H */