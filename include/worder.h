#ifndef WORDER_H
#define WORDER_H
#include <unistd.h>
#include "utils.h"

typedef enum 
{
    SEG_LITERAL,
    SEG_SINGLE_QUOTES,
    SEG_DOUBLE_QUOTES,
    SEG_ESCAPED,
    SEG_PARAM,
    SEG_CMDSUB,
    SEG_CMDSUB_BACKTICK,
    SEG_ARITH,
    SEG_TILDE,
} seg_types;

typedef struct
{
    seg_types seg_type;
    string text;
    size_t len;
} word_seg;

typedef struct 
{
    word_seg **segments;
} word;
word * getWord(string s);
#endif /* WORDER_H */