#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include "parser.h"
#include "input.h"

void get_prompt(void);
int test_tokenisator(char **buf);
int interactive_mode(char **buf);
int non_interactive_mode(char **buf, char *script_name);

int 
main(void)
{
    char *buffer;
    int terminal_use = isatty(STDIN_FILENO) ? 1 : 0;
    char *script_name = "test.sh";

    if (script_name)
    {
        if (non_interactive_mode(&buffer, script_name) == -1) return -1;
        test_tokenisator(&buffer);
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
    }

    return 0;
}

void 
get_prompt(void)
{
    write(2, "$ ", 2);
}

int 
interactive_mode(char **buf)
{
    size_t cap = 0;
    size_t len = 0;
    get_prompt();
    return read_line(buf, &cap, &len, stdin);
}

int 
non_interactive_mode(char **buf, char *script_name)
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