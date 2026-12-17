#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"
#include "tokenisator.h"
#include "utils.h"
#include "worder.h"

operators_type check_operator(c_string tkn);
int32_t check_io_redir(c_string tkn);
token * getToken(token_type type, token_data data);
void htokens_grow(size_t *curr_max_tok, token ***tokens);

token **
lexing_tokens(string *non_handled_tokens)
{
    size_t tok_num = 0;
    size_t Htok_num = 0;
    token_data data;
    data.IO = 0;
    size_t len_tokens = 15;
    token **tokens;
    if ((tokens = sh_malloc(sizeof(token *) * len_tokens)) == NULL) return NULL;

    if (non_handled_tokens != NULL)
    {
        while (non_handled_tokens[tok_num])
        {
            if (Htok_num == len_tokens)
            {
                htokens_grow(&len_tokens, &tokens);
                if (tokens == NULL) return NULL;
            }
            if ((data.Operator = check_operator(non_handled_tokens[tok_num])) != OPERATOR_UNKNOW) /* Operator */
            {
                if ((tokens[Htok_num] = getToken(OPERATOR, data)) == NULL) return NULL;
                tok_num++, Htok_num++;
            }
            else if (                                                                                     /* Io Redir */
                non_handled_tokens[tok_num + 1] &&
                !sh_isspace((const unsigned char )*non_handled_tokens[tok_num + 1]) && 
                (*(non_handled_tokens[tok_num + 1]) == '>' || *(non_handled_tokens[tok_num + 1]) == '<') &&
                (data.IO = check_io_redir(non_handled_tokens[tok_num])) != -1
            ) 
            {
                if ((tokens[Htok_num] = getToken(IO_REDIR, data)) == NULL) return NULL;
                tok_num++, Htok_num++;
            }
            else if (*(non_handled_tokens[tok_num]) == '\n')                                               /* New Line */
            {
                if ((tokens[Htok_num] = getToken(NEWLINE, data)) == NULL) return NULL;
                tok_num++, Htok_num++;
            }
            else if (sh_isspace((const unsigned char)*non_handled_tokens[tok_num])) tok_num++;           /* Space */
            else                                                                                            /* Word */
            {
                data.Word = getWord(non_handled_tokens[tok_num]);
                if ((tokens[Htok_num] = getToken(WORD, data)) == NULL) return NULL;
                tok_num++, Htok_num++;
            }
        }
    }

    data.IO = 0;
    if((tokens[Htok_num] = getToken(Eof, data)) == NULL) return NULL;
    return tokens; 
}

operators_type check_less_op(c_string less_op, unsigned char next_c);
operators_type check_great_op(unsigned char next_c);

operators_type
check_operator(c_string tkn)
{
    char next_c = *(tkn + 1);
    switch (*tkn) 
    {
        case '|':
            if (next_c && next_c == '|') return OPERATOR_ORIF;
            else return OPERATOR_PIPE;
        case '&':
            if (next_c && next_c == '&') return OPERATOR_ANDIF;
            else return OPERATOR_AMP;
        case ';':
            if (next_c && next_c == ';') return OPERATOR_DSEMI;
            else return OPERATOR_SEMI;
        case '<':
            return check_less_op(tkn, next_c);
        case '>':
            return check_great_op(next_c);
        case '(':
            return OPERATOR_LPAREN;
        case ')':
            return OPERATOR_RPAREN; 

        default: return OPERATOR_UNKNOW;
    }
}

operators_type
check_less_op(c_string less_op, unsigned char next_c)
{
    if (next_c)
    {
        if (next_c == '&') return OPERATOR_LESSAND;
        else if (next_c == '>') return OPERATOR_LESSGREAT;
        else if (next_c == '<') 
        {
            if (*(less_op + 2) && *(less_op + 2) == '-') return OPERATOR_DLESSDASH;
            else return OPERATOR_DLESS;
        }
        else return OPERATOR_UNKNOW;
    }
    else return OPERATOR_LESS;
}

operators_type
check_great_op(unsigned char next_c)
{
    if (next_c)
    {
        if (next_c == '>') return OPERATOR_DGREAT;
        else if (next_c == '&') return OPERATOR_GREATAND;
        else if (next_c == '|') return OPERATOR_CLOBBER;
        else return OPERATOR_UNKNOW;
    }
    else return OPERATOR_GREAT;
}

int32_t
check_io_redir(c_string tkn)
{
    uint32_t ret;
    c_string tmp = tkn;
    for (;*tmp; tmp++) {}
    char *end;
    ret = (uint32_t)(strtol((char *)tkn, &end, 10));
    if (*end != '\0') return -1;
    return ret;
}

token *
getToken(token_type type, token_data data)
{
    token *ret;
    if ((ret = sh_malloc(sizeof(token))) == NULL) return NULL;
    ret->type = type;
    ret->is = data;
    return ret;
}

void
htokens_grow(size_t *curr_max_tok, token ***tokens)
{
    void *tmp_tokens = realloc(*tokens, (*curr_max_tok * 2 + 1) * sizeof(token *));
    if (tmp_tokens == NULL)
    {
        perror("realloc failed");
        free(*tokens);
        return;
    }
    else  
    {
        *tokens = tmp_tokens;
        *curr_max_tok *= 2;
    }
}