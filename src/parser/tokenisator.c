#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "utils.h"

enum {
    SINGLE_QUOTES = '\'', DOUBLE_QUOTES = '"', BACKTICK = '`',
    PARENTHESES = ')', CURLY_BRACKETS = '}',
};

string add_token(string dest, string *token_num, c_string start_token, size_t len);
string handle_token(c_string s, c_string start_token, c_string buf);
string handle_operator(string current_p, c_string start_p);
string handle_quotes(c_string s, c_string buf, unsigned char c_quotes);
string handle_brackets(c_string s, c_string buf, unsigned char c_brackets);
string skip_spaces(c_string s);
string skip_comments(c_string s);
int sh_isspace(unsigned char c);
void tokens_grow(size_t *curr_max_tok, string **tokens, string *buf);

string *
get_tokens(c_string src)
{
    if (!src || *src == '\0') return NULL;
    c_string start_token = src;
    c_string tmp;
    c_string end_token = src;
    size_t len_token;
    size_t len_tokens = 15;
    size_t count_tokens = 0;
    string *tokens;
    if ((tokens = sh_malloc(sizeof(char *) * (len_tokens + 1))) == NULL) return NULL;

    string buf;
    if ((buf = sh_malloc(strlen((char *)src) + len_tokens)) == NULL) return NULL;
    string current_buf_p = buf;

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

string   
add_token(string dest, string *token_num, c_string start_token, size_t len)
{
    if (len <= 0) len = 1;
    memcpy(dest, start_token, len + 1);
    dest[len] = '\0';
    *token_num = dest;
    return (dest + len + 1);
}

string 
handle_token(c_string s, c_string start_token, c_string buf)
{
    for(; *s && !sh_isspace(*s); s++) 
    {
        switch (*s) 
        {
            case '\\': ++s; break;
            case '\'': s = handle_quotes(s, buf, SINGLE_QUOTES); break;
            case '"': s = handle_quotes(s, buf, DOUBLE_QUOTES); break;
            case '`': s = handle_quotes(s, buf, BACKTICK); break;
            case '\n': if (s <= start_token) s++; return (string)s;
            case '(': if (s <= start_token) s++; return (string)s;
            case ')': if (s <= start_token) s++; return (string)s;

            case '>': s = handle_operator((string)s, start_token); return (string)s;
            case '<': s = handle_operator((string)s, start_token); return (string)s;
            case '&': s = handle_operator((string)s, start_token); return (string)s;
            case '|': s = handle_operator((string)s, start_token); return (string)s;
            case ';': s = handle_operator((string)s, start_token); return (string)s;

            case '$':
                if (*(s + 1) && *(s + 1) == '(') s = handle_brackets(s, start_token, PARENTHESES);
                if (*(s + 1) && *(s + 1) == '{') s = handle_brackets(s, start_token, CURLY_BRACKETS);
                break;
        }
    }
    return (string)s;
}

int 
sh_isspace(const unsigned char c)
{
    return c != '\0' && (c == ' ' || (c != '\n' && c - '\t' < 5));
}

string
skip_spaces(c_string s)
{
    for ( ; sh_isspace(*s); s++) {}
    return (string)s;
}

string
skip_comments(c_string s)
{
    for ( ;*s != '\0' && *s != '\n'; s++) {}
    return (string)s;
}

string
handle_quotes(c_string s, c_string buf, unsigned char c_quotes)
{
    s++;
    for ( ; *s != c_quotes; s++)
    {
        if (*s == '\0') 
        {
            fprintf(stderr, "frsh: parsing '%s' : closing '\n", buf);
            return (string)s;
        }
        
        if ((c_quotes == '"' || c_quotes == '`') && *s == '\\') s++;
    }

    return (string)s;
}

string
handle_brackets(c_string s, c_string buf, unsigned char c_brackets)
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
            if (count == 0) return (string)s;
        }

        else if (*s == need_c) count++;
    }
    s++;
    return (string)s;
}

int
check_len_operator(c_string s)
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

string
handle_operator(string current_p, c_string start_p)
{
    string ret_p = current_p;
    if (current_p <= start_p)
    {
        ret_p += check_len_operator(current_p);
    }
    return ret_p;
}

void
tokens_grow(size_t *curr_max_tok, string **tokens, string *buf)
{
    string *tmp_tokens = realloc(*tokens, (*curr_max_tok * 2 + 1) * sizeof(char *));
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