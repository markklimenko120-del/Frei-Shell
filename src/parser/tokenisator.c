#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char * skip_spaces(char *s);
char * handle_quotes(char *s, const char *buf, char c_quotes);
void add_token(char **dest, const char *start_token, size_t len);
int check_doperator(const char *s);
char * handle_operator(char *current_p, const char *start_p);
char * skip_comments(char *comment_start);
int sh_isspace(char c); // TODO(markklimenko120-del) Написать реализацию, которая будет являться аналогом isspace() из ctype.h, но не будет засчитывать \n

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
                case EOF: goto add;
                case '\\': buf_s += 1; break;
                case '\'': buf_s = handle_quotes(buf_s, buf, SINGLE_QUOTES); break;
                case '"': buf_s = handle_quotes(buf_s, buf, DOUBLE_QUOTES); break;
                case '|': buf_s = handle_operator(buf_s, start_token); goto add;
                case '&': buf_s = handle_operator(buf_s, start_token); goto add;
                case ';': buf_s = handle_operator(buf_s, start_token); goto add;
                case '(': if (buf_s <= start_token) buf_s++; goto add;
                case ')': if (buf_s <= start_token) buf_s++; goto add;
                case '<': buf_s = handle_operator(buf_s, start_token); goto add;
                case '>': buf_s = handle_operator(buf_s, start_token); goto add;
                case '#': buf_s = skip_comments(buf_s); goto add;
                // TODO(markklimenko120-del) Добавить обработку символа первода строки
            }
        }

        add:
        if (*start_token != '#' && *start_token != '\0')
        {
            len_token = buf_s - start_token;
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
    char *token = malloc(sizeof(char) * len);
    memcpy(token, start_token, len);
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