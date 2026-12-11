#ifndef UTILS_H
#define UTILS_H
#include <stdlib.h>
typedef unsigned char * string;
typedef const unsigned char * c_string;
void * sh_malloc(size_t size);
int sh_isspace(const unsigned char c);
#endif /* UTILS_H */