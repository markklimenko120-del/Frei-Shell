#include <stddef.h>
#include <string.h>
#include "utils.h"
#include "worder.h"

typedef enum {
    NORMAT_STATE,
    SINGLE_QUOTES_STATE,
    DOUBLE_QUOTES_STATE,
    ESCAPE_STATE,
} state;

string 
checkWordDoubleQuotesState(c_string s)
{
    c_string tmp = s;
    for (; *tmp; tmp++)
    {
        switch (*tmp) 
        {
            case '\\': return (string)tmp;
            case '$': if (s != tmp) return (string)tmp; break;
            case '`': return (string)tmp;
            case '"': return (string)tmp;
        }
    }
    return (string)tmp;
}
word_seg *
createWordSeg(c_string start_seg, c_string end_seg, seg_type type)
{
    size_t len = end_seg - start_seg;
    string buf;
    if((buf = sh_malloc(len + 1)) == NULL) return NULL;
    memcpy(buf, start_seg, len);
    buf[len] = '\0';

    word_seg *seg;
    if ((seg = sh_malloc(sizeof(word_seg))) == NULL) return NULL;
    seg->seg_type = type;
    seg->text = buf;
    seg->len = len;
    return seg;
}