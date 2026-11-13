#include <ctype.h>
#include <stdlib.h>
#include <string.h>

char * skip_spaces(char *s);
void escape(char *s);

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
        
        for ( ; *s != '\0' && !isspace(*s); s++) {if (*s == '\\') {escape(s);s++;}}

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

void
escape(char *s)
{
    switch (s[1]) 
    {
        case '\0':
            break;

        default:
            memmove(s, s + 1, strlen(s));
            break;
    }
}

