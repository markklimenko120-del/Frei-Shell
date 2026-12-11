
#include <stdio.h>
#include <stdlib.h>
void *
sh_malloc(size_t size)
{
    if (size == 0) return NULL;
    void *tmp = malloc(size);
    if (tmp == NULL)
    {
        perror("non malloc");
        return NULL;
    }
    return tmp;
}