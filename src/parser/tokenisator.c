#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char * skip_spaces(char *s);
char * handle_quotes(char *s, const char *buf, char c_quotes);
void add_token(char **dest, const char *start_token, size_t len);

enum {SINGLE_QUOTES = '\'', DOUBLE_QUOTES = '"'};

char **
get_tokens(char *buf)
{
    if (*buf == '\0') return NULL;

    char *buf_s = buf;
    char *start_token;
    size_t len_token;
    char **tokens = malloc(sizeof(char *) * 50);
    int i = 0;

    while (*buf_s)
    {
        buf_s = skip_spaces(buf_s);
        start_token = buf_s;
        for ( ; *buf_s && !isspace((unsigned char)*buf_s); buf_s++)
        {
            switch (*buf_s) 
            {
                case '\'':
                    buf_s = handle_quotes(buf_s, buf, SINGLE_QUOTES);
                    break;
                
                case '"':
                    buf_s = handle_quotes(buf_s, buf, DOUBLE_QUOTES);
                    break;

                case '|':
                    if (buf_s > start_token) {buf_s--; goto add;}
                    goto add;

            }
        }

        add:
        if (*start_token != '\0')
        {
            len_token = buf_s - start_token;
            add_token(&tokens[i], start_token, len_token);
            i++, buf_s++;
        }
    }
    tokens[i] = NULL;
    return tokens;
}
    


void
add_token(char **dest, const char *start_token, size_t len)
{
    if (len <= 0) len = 1;
    char *token = malloc(sizeof(char) * len);
    memcpy(token, start_token, len);
    *dest = token;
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