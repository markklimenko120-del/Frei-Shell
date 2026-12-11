#ifndef LEXER_H
#define LEXER_H
#include <stdint.h>
#include "utils.h"
#include "worder.h"
typedef enum 
{
    OPERATOR_UNKNOW = -1,
    OPERATOR_PIPE, // |
    OPERATOR_ORIF, // ||
    OPERATOR_AMP, // &
    OPERATOR_ANDIF, // &&
    OPERATOR_SEMI, // ;
    OPERATOR_DSEMI, // ;;
    OPERATOR_LPAREN, // (
    OPERATOR_RPAREN, // )

    OPERATOR_LESS, // <
    OPERATOR_GREAT, // >
    OPERATOR_DGREAT, // >>
    OPERATOR_DLESS, // <<
    OPERATOR_DLESSDASH, // <<-
    OPERATOR_LESSAND, // <&
    OPERATOR_GREATAND, // >&
    OPERATOR_LESSGREAT, // <>
    OPERATOR_CLOBBER, // >|
} operators_type;

typedef enum 
{
    WORD,
    IO_REDIR,
    NEWLINE,
    Eof,
    OPERATOR,
} token_type;

typedef union 
{
    word *Word;
    operators_type Operator;
    int32_t IO;
} token_data;
typedef struct 
{
    token_type type;
    token_data is;
} token;

token ** lexing_tokens(string *non_handled_tokens);
#endif