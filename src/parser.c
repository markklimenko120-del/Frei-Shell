#include <ctype.h>
#include <stdlib.h>

char * skip_spaces(char *s);

char **
get_token(char *buf) 
{
    if (*buf == '\0') {return NULL;}

    char *s = buf;
    char *start_s = s;
    char **tokens = malloc(sizeof(char *) * 50);

    for (int i = 0; *s; i++)
    {
        start_s = skip_spaces(s);
        s = start_s;
        
        for ( ; (!isspace(*s)) && *s != '\0'; s++) {}

        if (*s == '\0')
        {
            if (*(s - 1) != ' ') {tokens[i] = start_s;}
            break;
        }
        *s = '\0';
        tokens[i] = start_s;
        s++;
        start_s = s;
    }

    return tokens;
}

char *
skip_spaces(char *s)
{
    char *skip = s;
    for ( ; isspace(*skip) && *(skip - 1) != '\\'; skip++) {}
    return skip;
}

