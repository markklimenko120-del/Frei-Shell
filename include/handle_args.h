#ifndef HANDLE_ARGS_H
#define HANDLE_ARGS_H
#include <cstdint>
typedef struct {
    uint16_t mask;
    char *script;
} args_res;

int handle_args(int argc, char *argv[]);
#endif /* HANDLE_ARGS_H*/