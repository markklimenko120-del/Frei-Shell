#define _POSIX_C_SOURCE 200809L
#include <sys/types.h>
#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int
read_line(char **buf, size_t *cap, size_t *len, FILE *fp)
{
    char *tmp = NULL;
    size_t tmp_cap = 0;
    ssize_t nread;

    nread = getline(&tmp, &tmp_cap, fp);
    if (nread == -1) {
        free(tmp);
        return -1;
    }

    size_t need = *len + (size_t)nread + 1;
    if (need > *cap) {
        size_t new_cap = *cap ? *cap : 128;
        while (new_cap < need)
            new_cap *= 2;
        char *p = realloc(*buf, new_cap);
        if (!p) {
            free(tmp);
            return -1;
        }
        *buf = p;
        *cap = new_cap;
    }

    memcpy(*buf + *len, tmp, (size_t)nread);
    *len += (size_t)nread;
    (*buf)[*len] = '\0';

    free(tmp);
    return 0;
}