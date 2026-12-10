#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"

operators_type check_operator(char *tkn);
token * getOperatorToken(operators_type type);
token * getNewLineToken(void);
token * getEofToken(void);

token **
lexing_tokens(char **non_handled_tokens)
{
    size_t tok_num = 0;
    operators_type op_type;
    token **tokens = malloc(sizeof(token *) * 50);
    if (tokens == NULL)
    {
        perror("non malloc");
        return NULL;
    }

    if (non_handled_tokens != NULL)
    {
        for (; non_handled_tokens[tok_num]; tok_num++)
        {
            if ((op_type = check_operator(non_handled_tokens[tok_num])) != OPERATOR_UNKNOW)
            {
                if ((tokens[tok_num] = getOperatorToken(op_type)) == NULL) return NULL;
            }
            else if (*(non_handled_tokens[tok_num]) == '\n')
            {
                if ((tokens[tok_num] = getNewLineToken()) == NULL) return NULL;
            }
        }
    }

    if((tokens[tok_num] = getEofToken()) == NULL) return NULL;
    return tokens; 
}

operators_type check_less_op(char *less_op, char next_c);
operators_type check_great_op(char next_c);

operators_type
check_operator(char *tkn)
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
check_less_op(char *less_op, char next_c)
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