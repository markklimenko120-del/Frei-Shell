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
#include "utils.h"

int
read_line(string *buf, size_t *cap, size_t *len, FILE *fp)
{
    string tmp = NULL;
    size_t tmp_cap = 0;
    ssize_t nread;

    nread = getline((char **)&tmp, &tmp_cap, fp);
    if (nread == -1) {
        free(tmp);
        return -1;
    }

    size_t need = *len + (size_t)nread + 1;
    if (need > *cap) {
        size_t new_cap = *cap ? *cap : 128;
        while (new_cap < need)
            new_cap *= 2;
        string p = realloc(*buf, new_cap);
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

off_t 
script_size(int fd)
{
    struct stat st;
    if (fstat(fd, &st) == -1)
        return -1;

    if (S_ISREG(st.st_mode)) return st.st_size;
    else if (S_ISDIR(st.st_mode)) fprintf(stderr, "error: it's the directory\n");
    else if (S_ISBLK(st.st_mode)) fprintf(stderr, "error: it's the block device\n");
    else if (S_ISCHR(st.st_mode)) fprintf(stderr, "error: it's the char device\n");
    else if (S_ISFIFO(st.st_mode)) fprintf(stderr, "error: it's the fifo\n");
    else if (S_ISSOCK(st.st_mode)) fprintf(stderr, "error: it's the socket\n");
    return -1;
}

int 
open_script(c_string script_name)
{
    int fd = open((char *)script_name, O_RDONLY);
    if (fd == -1) 
    {
        fprintf(stderr, "error: cannot open script\n");
        return -1;
    }

    return fd;
}

FILE *
fdopen_script(int fd)
{
    FILE *fp = fdopen(fd, "r");
    if (fp == NULL)
    {
        fprintf(stderr, "error: cannot create FILE from fd");
        return NULL;
    }
    return fp;
}

void 
get_prompt(void)
{
    write(2, "$ ", 2);
}

int 
interactive_mode(string *buf)
{
    size_t cap = 0;
    size_t len = 0;
    get_prompt();
    return read_line(buf, &cap, &len, stdin);
}

int 
non_interactive_mode(string *buf, c_string script_name)
{
    FILE *fp;
    size_t cap = 0;
    size_t len = 0;
    off_t scr_size;

    if (script_name)
    {
        int fd = open_script(script_name);
        if (fd == -1) return -1;

        scr_size = script_size(fd);
        if (scr_size == -1) return -1;

        fp = fdopen_script(fd);
        if (fp == NULL) return -1;
    }
    else 
    {
        fp = stdin;
        scr_size = -1;
    }

    while (!feof(fp))
    {
        if (ferror(fp))
        {
            fprintf(stderr, "error: cannot read");
            return -1;
        }
        read_line(buf, &cap, &len, fp);
    }
    return 0;
}