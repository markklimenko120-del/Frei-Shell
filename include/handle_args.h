#ifndef HANDLE_ARGS_H
#define HANDLE_ARGS_H
#include <stdint.h>
#include "utils.h"
enum {
    HELP_OPT = 1u << 0,
    VERSION_OPT = 1u << 1,
    SCRIPT_OPT = 1u << 2,
    UNKNOW_OPT = 1u << 3,
};
typedef struct {
    uint16_t mask;
    string script;
} args_res;

args_res * handle_args(int argc, char *argv[]);
#endif /* HANDLE_ARGS_H*/