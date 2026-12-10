#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "utils.h"

int 
sh_isspace(const unsigned char c)
{
    return c != '\0' && (c == ' ' || (c != '\n' && c - '\t' < 5));
}

void *
sh_malloc(size_t size)
{
    void *tmp = malloc(size);
    if (tmp == NULL)
    {
        perror("non malloc");
        return NULL;
    }
    return tmp;
}