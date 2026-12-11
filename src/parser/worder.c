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

word_seg *
createWordSeg(string start_seg, string end_seg, seg_type type)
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