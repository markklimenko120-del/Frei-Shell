#define _POSIX_C_SOURCE 200809L
#include <sys/types.h>
#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

int 
read_line(char **buf, ssize_t *nbuf, FILE *fp)
{
    *nbuf = getline(buf, nbuf, fp);
    if (*nbuf == -1) return -1;
    return 0;
}