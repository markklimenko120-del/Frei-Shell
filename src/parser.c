#define IS_ESCAPABLE_IN_DQUOTES(c) \
    ((c) != '\0' && (c) == '$' || (c) == '\\' || (c) == '"' || (c) == '\n' || (c) == '\'')

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char * skip_spaces(char *s);
char * handle_single_quotes(char *s, const char *buf);
char * handle_double_quotes(char *s, const char *buf);
char * unescape(char *s);

char **
get_tokens(char *buf)
{
    if (*buf == '\0') {return NULL;}

    char cmd[4096];
    char *cmd_s = cmd;
    char *buf_s = buf;
    char *start_token;
    size_t len;
    char **tokens = malloc(sizeof(char *) * 50);
    int i = 0;
    int token_add;

    while (*buf_s)
    {
        buf_s = skip_spaces(buf_s);
        start_token= buf_s;
        token_add = 0;
        while (*buf_s && !isspace((unsigned char)*buf_s))
        {
            if (*buf_s == '\\')
            {
                buf_s = unescape(buf_s);
                buf_s++;
            }

            else if (*buf_s == '\'')
            {
                buf_s = handle_single_quotes(buf_s, buf);
                token_add = 1;
            }
            
            else if (*buf_s == '"')
            {
                buf_s = handle_double_quotes(buf_s, buf);
                token_add = 1;
            }

            else {buf_s++;}
        }

        if (buf_s > start_token) {token_add = 1;}
        if (token_add)
        {
            len = buf_s - start_token;
            memcpy(cmd_s, start_token, len);
            cmd_s[len] = '\0';
            tokens[i] = cmd_s;
            i++;
            cmd_s += len + 1;
        }
    }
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
unescape_for_double_quotes(char *s)
{
    if (IS_ESCAPABLE_IN_DQUOTES(s[1]))
    {
        memmove(s, s + 1, strlen(s));
    }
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

char *
handle_double_quotes(char *s, const char *buf)
{
    char *start_q = s;
    s++;
    for ( ; *s != '"'; s++)
    {
        if (*s == '\0')
        {
            fprintf(stderr, "frsh: parsing '%s' : closing \"\n", buf);
            return s;
        }
        else if (*s == '\\')
        {
            s = unescape_for_double_quotes(s);
        }
    }
    memmove(s, s + 1, strlen(s));
    memmove(start_q, start_q + 1, strlen(start_q));
    s--;
    return s;
}