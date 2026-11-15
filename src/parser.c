#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    NORMAL_STATE = 1,
    SINGLE_QUOTES_STATE = 2,
    DOUBLE_QUOTES_STATE = 3,
    ESCAPE_STATE = 4,
} state_t;

char * skip_spaces(char *s);
char * handle_single_quotes(char *s, const char *buf);
char * unescape(char *s);

char **
get_tokens(char *buf)
{
    if (*buf == '\0') {return NULL;}

    state_t State;
    char *s = skip_spaces(buf);
    char *start_s = s;
    char **tokens = malloc(sizeof(char *) * 50);
    int i;

    for (i = 0; *s; i++)
    {
        State = NORMAL_STATE;
        s = skip_spaces(s);
        start_s = s;

        for ( ; *s != '\0' && !isspace(*s); s++)
        {
            if (*s == '\\') 
            {
                State = ESCAPE_STATE;
                s = unescape(s);
            }

            else if (*s == '\'') 
            {
                State = SINGLE_QUOTES_STATE; 
                s = handle_single_quotes(s, buf);
                if (isspace(*s)) {break;}
            } 
        }

        if (*s == '\0')
        {
            if (s > start_s) {tokens[i] = start_s; i++;}
            break;
        }
        *s = '\0';
        tokens[i] = start_s;
        s++;
        start_s = s; 
    }
    tokens[i] = NULL;
    return tokens;
}

char *
skip_spaces(char *s)
{
    for ( ; isspace(*s); s++) {}
    return s;
}

char *
unescape(char *s)
{
    if (s[1] != '\0') {memmove(s, s + 1, strlen(s));}
    return s;
}

char *
handle_single_quotes(char *s, const char *buf)
{
    char *start_q = s;
    s++;
    for ( ; *s != '\''; s++)
    {
        if (*s == '\0') 
        {
            fprintf(stderr, "frsh: parsing '%s' : closing '\n", buf);
            return s;
        }
    }

    memmove(s, s + 1, strlen(s));
    memmove(start_q, start_q + 1, strlen(start_q));
    s--;;
    return s;
}