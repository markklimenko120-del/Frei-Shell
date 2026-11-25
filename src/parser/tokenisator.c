#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void add_token(char **dest, const char *start_token, size_t len);
char * handle_quotes(char *s, const char *buf, char c_quotes);
char * handle_operator(char *current_p, const char *start_p);
char * skip_comments(char *comment_start);
char * skip_spaces(char *s);
int check_doperator(const char *s);
int sh_isspace(char c); 

enum {SINGLE_QUOTES = '\'', DOUBLE_QUOTES = '"'};

char **
get_tokens(char *buf)
{
    if (*buf == '\0') return NULL;

    char *current_c = buf;
    char *start_token;
    size_t len_token;
    char **tokens = malloc(sizeof(char *) * 50);
    int i = 0;

    while (*current_c)
    {
        current_c = skip_spaces(current_c);
        start_token = current_c;
        for ( ; *current_c && !sh_isspace((unsigned char)*current_c); current_c++)
        {
            switch (*current_c) 
            {
                case EOF: goto add;
                case '\\': current_c += 1; break;
                case '\'': current_c = handle_quotes(current_c, buf, SINGLE_QUOTES); break;
                case '"': current_c = handle_quotes(current_c, buf, DOUBLE_QUOTES); break;
                case '|': current_c = handle_operator(current_c, start_token); goto add;
                case '&': current_c = handle_operator(current_c, start_token); goto add;
                case ';': current_c = handle_operator(current_c, start_token); goto add;
                case '(': if (current_c <= start_token) current_c++; goto add;
                case ')': if (current_c <= start_token) current_c++; goto add;
                case '<': current_c = handle_operator(current_c, start_token); goto add;
                case '>': current_c = handle_operator(current_c, start_token); goto add;
                case '#': current_c = skip_comments(current_c); goto add;
                case '\n': if (current_c <= start_token) current_c++; goto add;
            }
        }

        add:
        if (*start_token != '#' && *start_token != '\0')
        {
            len_token = current_c - start_token;
            add_token(&tokens[i], start_token, len_token);
            i++;
        }
    }
    tokens[i] = NULL;
    return tokens;
}
    


void
add_token(char **dest, const char *start_token, size_t len)
{
    if (len <= 0) len = 1;
    char *token = malloc(sizeof(char) * len + 1);
    memcpy(token, start_token, len);
    token[len] = '\0';
    *dest = token;
}

int 
check_doperator(const char *s)
{
    int ret = 1;
    if (s[1] == '\0') ret = 1;
    if (s[0] == s[1] || s[1] == '&') ret = 2;
    if (s[2] && s[2] == '-') ret = 3;
    return ret;
}

char *
handle_operator(char *current_p, const char *start_p)
{
    char *ret_p = current_p;
    if (current_p <= start_p)
    {
        ret_p += check_doperator(current_p);
    }
    return ret_p;
}

char *
skip_comments(char *comment_start)
{
    char *current_p = comment_start;
    for ( ;*current_p != '\0' && *current_p != '\n'; current_p++) {}
    return current_p;
}

char *
skip_spaces(char *s)
{
    for ( ; sh_isspace(*s); s++) {}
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

int 
sh_isspace(char c)
{
    return c == ' ' || (c != '\n' && (unsigned)c - '\t' < 5);
}