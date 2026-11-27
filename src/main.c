#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include "parser.h"
#include "input.h"

void get_prompt(void);
int test_tokenisator(char **buf);
int interactive_mode(char **buf, ssize_t *nbuf);

int 
main(void)
{
    char *buffer;
    ssize_t nbuffer = 0;
    int terminal_use = isatty(STDIN_FILENO) ? 1 : 0;

    if (terminal_use)
    {
        while (interactive_mode(&buffer, &nbuffer) >= 0)
        {
            test_tokenisator(&buffer);
        }
    }

    return 0;
}

void 
get_prompt(void)
{
    write(2, "$ ", 2);
}

int 
interactive_mode(char **buf, ssize_t *nbuf)
{
    size_t cap = 0;
    size_t len = 0;
    get_prompt();
    return read_line(buf, &cap, &len, stdin);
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