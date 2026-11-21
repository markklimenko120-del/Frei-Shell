#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char * skip_spaces(char *s);
char * handle_quotes(char *s, const char *buf, char c_quotes);

enum {SINGLE_QUOTES = '\'', DOUBLE_QUOTES = '"'};

char **
get_tokens(char *buf)
{
    if (*buf == '\0') {return NULL;}

    char *buf_s = buf;
    char *start_token;
    char **tokens = malloc(sizeof(char *) * 50);
    char *token;
    int i = 0;
    
    for ( ;*buf_s ; buf_s++)
    {
        buf_s = skip_spaces(buf_s);
        start_token = buf_s;
        for ( ; *buf_s && !isspace((unsigned char)*buf_s); buf_s++)
        {
            if (*buf_s == '\'') buf_s = handle_quotes(buf_s, buf, SINGLE_QUOTES);
            else if (*buf_s == '"') buf_s = handle_quotes(buf_s, buf, DOUBLE_QUOTES);
        }

        if (buf_s > start_token)
        {
            token = malloc(sizeof(char) * (buf_s - start_token));
            memcpy(token, start_token, (buf_s - start_token));
            tokens[i] = token;
            i++;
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
handle_quotes(char *s, const char *buf, char c_quotes)
{
    s++;
    for ( ; *s != c_quotes; s++)
    {
        if (*s == '\0') 
        {
            fprintf(stderr, "frsh: parsing '%s' : closing '\n", buf);
            return s;
        }
    }

    return s;
}