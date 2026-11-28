#include <stdio.h>
#include <sys/types.h>
#ifndef INPUT_H
#define INPUT_H
int read_line(char **buf, size_t *cap, size_t *len, FILE *fp);
int open_script(const char *script_name);
FILE * fdopen_script(int fd);
off_t script_size(int fd);
int interactive_mode(char **buf);
int non_interactive_mode(char **buf, const char *script_name);
#endif /* INPUT_H */