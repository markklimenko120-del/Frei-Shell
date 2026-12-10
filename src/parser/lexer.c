#include <stddef.h>
#include "lexer.h"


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