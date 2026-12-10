#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
enum {
    SINGLE_QUOTES = '\'', DOUBLE_QUOTES = '"', BACKTICK = '`',
    PARENTHESES = ')', CURLY_BRACKETS = '}',
};

char * add_token(char *dest, char **token_num, const char *start_token, size_t len);
char * handle_token(const unsigned char *s, const unsigned char *start_token, const char *buf);
char * handle_operator(unsigned char *current_p, const unsigned char *start_p);
char * handle_quotes(const unsigned char *s, const char *buf, const char c_quotes);
char * handle_brackets(const unsigned char *s, const unsigned char *buf, char c_brackets);
char * skip_spaces(const unsigned char *s);
char * skip_comments(const unsigned char *s);
int sh_isspace(const unsigned char c);
void tokens_grow(size_t *curr_max_tok, char ***tokens, char **buf);

char  **
get_tokens(const char *src)
{
    if (!src || *src == '\0') return NULL;
    const char *start_token = src;
    const char *tmp;
    const char *end_token = src;
    size_t len_token;
    size_t len_tokens = 15;
    size_t count_tokens = 0;
    char **tokens = malloc(sizeof(char *) * (len_tokens + 1));
    if (tokens == NULL)
    {
        perror("malloc failed");
        return NULL;
    }
    char *buf = malloc(strlen(src) + len_tokens);
    char *current_buf_p = buf;
    if (buf == NULL)
    {
        perror("malloc failed");
        return NULL;
    }

    while(*start_token)
    {
        if ((tmp = skip_spaces((unsigned char *)start_token)) > start_token)
        {
            current_buf_p = add_token(current_buf_p, &(tokens[count_tokens]), start_token, 1);
            count_tokens++;
            start_token = tmp;
        }
        start_token = skip_spaces((unsigned char *)start_token);
        if ((unsigned char)*start_token == '#') start_token = skip_comments((unsigned char*)start_token);
        end_token = handle_token((unsigned char *)start_token, (unsigned char *)start_token, buf);

        if (count_tokens == len_tokens)
        {
            tokens_grow(&len_tokens, &tokens, &buf);
            if (tokens == NULL) return NULL;
        }

        if (*start_token != '#' && *start_token != '\0')
        {
            len_token = end_token - start_token;
            current_buf_p = add_token(current_buf_p, &(tokens[count_tokens]), start_token, len_token);
            count_tokens++;
        }
        start_token = end_token;
    }
    tokens[count_tokens] = NULL;
    return tokens;
}

char *  
add_token(char *dest, char **token_num, const char *start_token, size_t len)
{
    if (len <= 0) len = 1;
    memcpy(dest, start_token, len + 1);
    dest[len] = '\0';
    *token_num = dest;
    return (dest + len + 1);
}

char *
handle_token(const unsigned char *s, const unsigned char *start_token, const char *buf)
{
    for(; *s && !sh_isspace(*s); s++) 
    {
        switch (*s) 
        {
            case '\\': ++s; break;
            case '\'': s = (const unsigned char *)handle_quotes(s, buf, SINGLE_QUOTES); break;
            case '"': s = (const unsigned char *)handle_quotes(s, buf, DOUBLE_QUOTES); break;
            case '`': s = (const unsigned char *)handle_quotes(s, buf, BACKTICK); break;
            case '\n': if (s <= start_token) s++; return (char *)s;
            case '(': if (s <= start_token) s++; return (char *)s;
            case ')': if (s <= start_token) s++; return (char *)s;

            case '>': s = (const unsigned char *)handle_operator((unsigned char *)s, start_token); return (char *)s;
            case '<': s = (const unsigned char *)handle_operator((unsigned char *)s, start_token); return (char *)s;
            case '&': s = (const unsigned char *)handle_operator((unsigned char *)s, start_token); return (char *)s;
            case '|': s = (const unsigned char *)handle_operator((unsigned char *)s, start_token); return (char *)s;
            case ';': s = (const unsigned char *)handle_operator((unsigned char *)s, start_token); return (char *)s;

            case '$':
                if (*(s + 1) && *(s + 1) == '(') s = (const unsigned char *)handle_brackets(s, start_token, PARENTHESES);
                if (*(s + 1) && *(s + 1) == '{') s = (const unsigned char *)handle_brackets(s, start_token, CURLY_BRACKETS);
                break;
        }
    }
    return (char *)s;
}

int 
sh_isspace(const unsigned char c)
{
    return c != '\0' && (c == ' ' || (c != '\n' && c - '\t' < 5));
}

char *
skip_spaces(const unsigned char *s)
{
    for ( ; sh_isspace(*s); s++) {}
    return (char *)s;
}

char *
skip_comments(const unsigned char *s)
{
    for ( ;*s != '\0' && *s != '\n'; s++) {}
    return (char *)s;
}

char *
handle_quotes(const unsigned char *s, const char *buf, const char c_quotes)
{
    s++;
    for ( ; *s != c_quotes; s++)
    {
        if (*s == '\0') 
        {
            fprintf(stderr, "frsh: parsing '%s' : closing '\n", buf);
            return (char *)s;
        }
        
        if ((c_quotes == '"' || c_quotes == '`') && *s == '\\') s++;
    }

    return (char *)s;
}

char *
handle_brackets(const unsigned char *s, const unsigned char *buf, char c_brackets)
{
    s += 2;
    int count = 1;
    char need_c;
    if (c_brackets == CURLY_BRACKETS) need_c = '{';
    else need_c = '(';

    for(;;s++)
    {
        if (*s == '\0')
        {
            fprintf(stderr, "frsh: parsing '%s' : missing closing )\n", buf);
            return NULL;
        }

        else if (*s == c_brackets)
        {
            count--;
            if (count == 0) return (char *)s;
        }

        else if (*s == need_c) count++;
    }
    s++;
    return (char *)s;
}

int
check_len_operator(const unsigned char *s)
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
handle_operator(unsigned char *current_p, const unsigned char *start_p)
{
    unsigned char *ret_p = current_p;
    if (current_p <= start_p)
    {
        ret_p += check_len_operator(current_p);
    }
    return (char *)ret_p;
}

void
tokens_grow(size_t *curr_max_tok, char ***tokens, char **buf)
{
    char **tmp_tokens = realloc(*tokens, (*curr_max_tok * 2 + 1) * sizeof(char *));
    if (tmp_tokens == NULL)
    {
        perror("realloc failed");
        free(*tokens);
        free(*buf);
        return;
    }
    else  
    {
        *tokens = tmp_tokens;
        *curr_max_tok *= 2;
    }
}