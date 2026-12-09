#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void add_token(char **dest, const char *start_token, size_t len);
char * handle_quotes(char *s, const char *buf, char c_quotes);
char * handle_operator(char *current_p, const char *start_p);
char * skip_comments(char *comment_start);
char * skip_spaces(char *s);
char * check_io_redir(const char *s);
int check_len_operator(const char *s);
int sh_isspace(char c); 
char ** tokens_grow(size_t curr_max_tok, char **old_tokens);

enum {SINGLE_QUOTES = '\'', DOUBLE_QUOTES = '"'};

char **
get_tokens(char *buf)
{
    if (!buf || *buf == '\0') return NULL;

    char *current_c = buf;
    char *start_token;
    size_t len_token;
    size_t len_tokens = 50;
    char **tokens = malloc(sizeof(char *) * (len_tokens + 1));
    char **tmp;
    char *tmp_p;
    size_t i = 0;

    while (*current_c)
    {
        current_c = skip_spaces(current_c);
        start_token = current_c;
        if (*start_token == '#') current_c = skip_comments(current_c);
        for ( ; *current_c && !sh_isspace((unsigned char)*current_c); current_c++)
        {
            switch (*current_c) 
            {
                //Base
                case EOF: goto add;
                case '\\': current_c += 1; break;
                case '\'': current_c = handle_quotes(current_c, buf, SINGLE_QUOTES); break;
                case '"': current_c = handle_quotes(current_c, buf, DOUBLE_QUOTES); break;
                case '\n': if (current_c <= start_token) current_c++; goto add;
                //Operators
                case '|': current_c = handle_operator(current_c, start_token); goto add;
                case '&': current_c = handle_operator(current_c, start_token); goto add;
                case ';': current_c = handle_operator(current_c, start_token); goto add;
                case '(': if (current_c <= start_token) current_c++; goto add;
                case ')': if (current_c <= start_token) current_c++; goto add;
                case '<': current_c = handle_operator(current_c, start_token); goto add;
                case '>': current_c = handle_operator(current_c, start_token); goto add;
                //IO Redirs
                case '0': tmp_p = check_io_redir(current_c); if (tmp_p) {current_c = tmp_p; goto add;}
                case '1': tmp_p = check_io_redir(current_c); if (tmp_p) {current_c = tmp_p; goto add;}
                case '2': tmp_p = check_io_redir(current_c); if (tmp_p) {current_c = tmp_p; goto add;}
                case '3': tmp_p = check_io_redir(current_c); if (tmp_p) {current_c = tmp_p; goto add;}
                case '4': tmp_p = check_io_redir(current_c); if (tmp_p) {current_c = tmp_p; goto add;}
                case '5': tmp_p = check_io_redir(current_c); if (tmp_p) {current_c = tmp_p; goto add;}
                case '6': tmp_p = check_io_redir(current_c); if (tmp_p) {current_c = tmp_p; goto add;}
                case '7': tmp_p = check_io_redir(current_c); if (tmp_p) {current_c = tmp_p; goto add;}
                case '8': tmp_p = check_io_redir(current_c); if (tmp_p) {current_c = tmp_p; goto add;}
                case '9': tmp_p = check_io_redir(current_c); if (tmp_p) {current_c = tmp_p; goto add;} 
            }
        }

        add:
        if (i == len_tokens)
        {
            tmp = tokens_grow(len_tokens, tokens);
            if (tmp == NULL) 
            {
                fprintf(stderr, "error: failed to grow tokens array from %zu to %zu tokens", len_tokens, len_tokens + 10);
                return NULL;
            }
            else 
            {
                tokens = tmp;
                len_tokens += 10;
            }
        }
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

char * 
check_io_redir(const char *s)
{
    char *tmp = s;
    for (; *tmp && (*tmp != '<' && *tmp != '>'); tmp++) 
    {
        if (*tmp != '<' && *tmp != '>' && ((unsigned char)*tmp < '0' || (unsigned char)*tmp > '9')) return NULL;
    }
    if (*tmp != '<' && *tmp != '>') return NULL;
    return tmp;
}

int
check_len_operator(const char *s)
{
    int ret = 1;
    if (s[1] == '\0') ret = 1;
    else 
    {
        if (s[0] == s[1]) 
        {
            if (s[2] && s[2] == '-') ret = 3;
            else ret = 2;
        } 

        else if (s[1] == '&' || s[1] == '>' || s[1] == '|') ret = 2;
    }
    return ret;
}

char *
handle_operator(char *current_p, const char *start_p)
{
    char *ret_p = current_p;
    if (current_p <= start_p)
    {
        ret_p += check_len_operator(current_p);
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
        
        if (c_quotes == '"' && *s == '\\') s++;
    }

    return s;
}

int 
sh_isspace(char c)
{
    return c == ' ' || (c != '\n' && (unsigned)c - '\t' < 5);
}

char **
tokens_grow(size_t curr_max_tok, char **old_tokens)
{
    char **new_tokens = realloc(old_tokens, (curr_max_tok + 11) * sizeof(char *));
    if (new_tokens != NULL)
    {
        return new_tokens;
    }
    else 
    {
        return NULL;
    }
}