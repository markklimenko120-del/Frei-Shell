#include <stdio.h>
#include "parser.h"

#define TEST_BUF "#Neccesary for test comment\n#Neccesary for test double-line comment\nls -la\n#Neccesary for test comment after command" 

int 
main(void)
{
    char s[1024] = TEST_BUF;
    char *cmd = s;

    char **tokens = get_tokens(cmd);

    if (!tokens) {return 0;}
    for (int i = 0; tokens[i]; i++) 
    {
        printf("TOKEN #%d: %s\n", i, tokens[i]);
    }
    return 0;
}