#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "tokenisator.h"
#include "lexer.h"
#include "input.h"
#include "handle_args.h"
#include "utils.h"

int test_lexer(string buf);

int 
main(int argc, char *argv[])
{
    string script_name = NULL;
    if (argc > 1)
    {
        args_res *res = handle_args(argc, argv);
        if (res->mask & UNKNOW_OPT) return -1;
        if (res->mask & (HELP_OPT | VERSION_OPT)) return 0;
        script_name = res->script ? res->script : NULL;
    }
    string buffer;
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
            free(buffer);
        }
    }
    else  
    {
        if (non_interactive_mode(&buffer, script_name) == -1) return -1;
        test_lexer(buffer);
        free(buffer);
    }

    return 0;
}

int 
test_lexer(string buf)
{
    string *tokens = get_tokens(buf);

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
                printf("TOKEN #%d: WORD:\n", i);
                for (int seg = 0; handled_tokens[i]->is.Word->segments[seg]; seg++)
                {
                    printf("    SEG #%d: ", seg);
                    fflush(stdout);
                    write(STDOUT_FILENO, handled_tokens[i]->is.Word->segments[seg]->text, handled_tokens[i]->is.Word->segments[seg]->len);
                    write(STDOUT_FILENO, "\n", 1);
                }
                break;
        }
    }
    free(handled_tokens);
    return 0;
}