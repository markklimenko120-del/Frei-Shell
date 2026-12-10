#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
#include "tokenisator.h"

operators_type check_operator(const char *tkn);
int32_t check_io_redir(const char *tkn);
token * getOperatorToken(operators_type type);
token * getIoRedirToken(uint32_t io);
token * getWordToken(const char *tkn);
token * getNewLineToken(void);
token * getEofToken(void);

token **
lexing_tokens(const char **non_handled_tokens)
{
    size_t tok_num = 0;
    size_t Htok_num = 0;
    operators_type op_type;
    int32_t io;
    token **tokens = malloc(sizeof(token *) * 50);
    if (tokens == NULL)
    {
        perror("non malloc");
        return NULL;
    }

    if (non_handled_tokens != NULL)
    {
        while (non_handled_tokens[tok_num])
        {
            if ((op_type = check_operator(non_handled_tokens[tok_num])) != OPERATOR_UNKNOW) /* Operator */
            {
                if ((tokens[Htok_num] = getOperatorToken(op_type)) == NULL) return NULL;
                tok_num++, Htok_num++;
            }
            else if (                                                                            /* Io Redir */
                non_handled_tokens[tok_num + 1] &&
                !sh_isspace((const unsigned char )*non_handled_tokens[tok_num + 1]) && 
                (*(non_handled_tokens[tok_num + 1]) == '>' || *(non_handled_tokens[tok_num + 1]) == '<') &&
                (io = check_io_redir(non_handled_tokens[tok_num])) != -1
            ) 
            {
                if ((tokens[Htok_num] = getIoRedirToken((uint32_t)io)) == NULL) return NULL;
                tok_num++, Htok_num++;
            }
            else if (*(non_handled_tokens[tok_num]) == '\n')                                    /* New Line */
            {
                if ((tokens[Htok_num] = getNewLineToken()) == NULL) return NULL;
                tok_num++, Htok_num++;
            }
            else if (sh_isspace((const unsigned char)*non_handled_tokens[tok_num])) tok_num++;/* Space */
            else                                                                                 /* Word */
            {
                if ((tokens[Htok_num] = getWordToken(non_handled_tokens[tok_num])) == NULL) return NULL;
                tok_num++, Htok_num++;
            }
        }
    }

    if((tokens[Htok_num] = getEofToken()) == NULL) return NULL;
    return tokens; 
}

operators_type check_less_op(const char *less_op, char next_c);
operators_type check_great_op(char next_c);

operators_type
check_operator(const char *tkn)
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
check_less_op(const char *less_op, char next_c)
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
check_great_op(char next_c)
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
check_io_redir(const char *tkn)
{
    uint32_t ret;
    const char *tmp = tkn;
    for (;*tmp; tmp++) {}
    char *end;
    ret = (uint32_t)(strtol(tkn, &end, 10));
    if (*end != '\0') return -1;
    return ret;
}

token *
getOperatorToken(operators_type type)
{
    token *ret = malloc(sizeof(token));
    if (ret == NULL) 
    {
        perror("non malloc");
        return NULL;
    }
    ret->type = OPERATOR;
    ret->is.Operator = type;
    return ret;
} 

token *
getIoRedirToken(uint32_t io)
{
    token *ret = malloc(sizeof(token));
    if (ret == NULL) 
    {
        perror("non malloc");
        return NULL;
    }
    ret->type = IO_REDIR;
    ret->is.IO = io;
    return ret;
}

token *
getWordToken(const char *tkn)
{
    token *ret = malloc(sizeof(token));
    if (ret == NULL) 
    {
        perror("non malloc");
        return NULL;
    }
    ret->type = WORD;
    ret->is.Word = tkn;
    return ret;
}

token *
getNewLineToken(void)
{

    token *ret = malloc(sizeof(token));
    if (ret == NULL) 
    {
        perror("non malloc");
        return NULL;
    }
    ret->type = NEWLINE;
    ret->is.Word = NULL;
    return ret;
}

token *
getEofToken(void)
{
    token *ret = malloc(sizeof(token));
    if (ret == NULL) 
    {
        perror("non malloc");
        return NULL;
    }
    ret->type = Eof;
    ret->is.Word = NULL;
    return ret;
}