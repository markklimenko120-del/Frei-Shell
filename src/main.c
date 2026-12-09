#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "tokenisator.h"
#include "input.h"
#include "handle_args.h"

int test_tokenisator(char **buf);

int 
main(int argc, char *argv[])
{
    char *script_name = NULL;
    if (argc > 1)
    {
        args_res *res = handle_args(argc, argv);
        if (res->mask & UNKNOW_OPT) return -1;
        if (res->mask & (HELP_OPT | VERSION_OPT)) return 0;
        script_name = res->script ? res->script : NULL;
    }
    char *buffer;
    int terminal_use = isatty(STDIN_FILENO) ? 1 : 0;

    if (script_name)
    {
        if (non_interactive_mode(&buffer, script_name) == -1) return -1;
        test_tokenisator(&buffer);
        free(buffer);
    }
    else if (terminal_use)
    {
        while (interactive_mode(&buffer) >= 0)
        {
            test_tokenisator(&buffer);
        }
    }
    else  
    {
        if (non_interactive_mode(&buffer, script_name) == -1) return -1;
        test_tokenisator(&buffer);
    }

    return 0;
}

int 
test_tokenisator(char **buf)
{
    char **tokens = get_tokens(*buf);
    if (!tokens) return 0;

    for (int i = 0; tokens[i]; i++)
    {
        printf("TOKEN #%d: %s\n", i, tokens[i]);
    }
    return 0;
}