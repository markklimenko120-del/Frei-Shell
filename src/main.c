#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "tokenisator.h"
#include "lexer.h"
#include "input.h"
#include "handle_args.h"

int test_lexer(char *buf);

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
        test_lexer(buffer);
        free(buffer);
    }
    else if (terminal_use)
    {
        while (interactive_mode(&buffer) >= 0)
        {
            test_lexer(buffer);
        }
    }
    else  
    {
        if (non_interactive_mode(&buffer, script_name) == -1) return -1;
        test_lexer(buffer);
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

int 
test_lexer(char *buf)
{
    const char **tokens = (const char **)get_tokens(buf);
    if (!tokens) return 1;

    token **handled_tokens = lexing_tokens(tokens);
    if (!handled_tokens) return 1;
    for (int i = 0; handled_tokens[i]; i++)
    {
        switch (handled_tokens[i]->type) 
        {
            case IO_REDIR:
                printf("TOKEN #%d: IO_REDIR: %d\n", i, handled_tokens[i]->is.IO);
                break;
            case NEWLINE:
                printf("TOKEN #%d: NEWLINE\n", i);
                break;
            case Eof:
                printf("TOKEN #%d: EOF\n", i);
                break;
            case OPERATOR:
                printf("TOKEN #%d: OPERATOR: %d\n", i, handled_tokens[i]->is.Operator);
                break;
            case WORD:
                printf("TOKEN #%d: WORD: %s\n", i, handled_tokens[i]->is.Word);
                break;
        }
    }
    return 0;
}