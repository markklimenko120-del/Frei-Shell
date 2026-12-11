#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "utils.h"
#include "worder.h"

typedef enum {
    NORMAL_STATE,
    SINGLE_QUOTES_STATE,
    DOUBLE_QUOTES_STATE,
    ESCAPE_STATE,
} state;

word * getWord(string tkn);
word_seg * createWordSeg(c_string start_seg, c_string end_seg, seg_type seg);
seg_type checkSegType(string s);
string checkWordNormalState(string s);
string checkWordSingleQuotesState(string s, seg_type type);
string checkWordDoubleQuotesState(c_string s);
string unescape(string s);
string unescape_for_double_quotes(string s);

word *
getWord(string tkn)
{
    string tmp = tkn;
    string start_seg;
    state State = NORMAL_STATE;
    state old_State = NORMAL_STATE;
    word_seg *tmp_seg;
    seg_type type;
    int i;

    word_seg **segments = malloc(sizeof(word_seg *) * 50);
    if (segments == NULL)
    {
        fprintf(stderr, "error: non malloc in checkWord\n");
    }

    for (i = 0; *tmp; i++)
    {
        switch ((type = checkSegType(tmp))) 
        {
            case SEG_SINGLE_QUOTES: tmp++; State = SINGLE_QUOTES_STATE; break;
            case SEG_CMDSUB: tmp += 2; State = SINGLE_QUOTES_STATE; break;
            case SEG_CMDSUB_BACKTICK: tmp += 2; State = SINGLE_QUOTES_STATE; break;
            case SEG_ARITH: tmp +=3; State = SINGLE_QUOTES_STATE; break;
            case SEG_DOUBLE_QUOTES: tmp++; State = DOUBLE_QUOTES_STATE; break;
            case SEG_ESCAPED: State = ESCAPE_STATE; break;
            case SEG_LITERAL: break;
            case SEG_TILDE: break;
            case SEG_PARAM: break;
        }
        start_seg = tmp;

        switch (State) 
        {
            case NORMAL_STATE:
                tmp = checkWordNormalState(tmp);
                tmp_seg = createWordSeg(start_seg, tmp, type);
                break; 
            case SINGLE_QUOTES_STATE:
                tmp = checkWordSingleQuotesState(tmp, type);
                if (tmp == NULL) return NULL;
                tmp_seg = createWordSeg(start_seg, tmp, type);
                tmp++;
                State = NORMAL_STATE;
                break;
            case DOUBLE_QUOTES_STATE:
                tmp = checkWordDoubleQuotesState(tmp);
                if (*tmp == '$' || *tmp == '`' || *tmp == '\\') 
                {
                    old_State = DOUBLE_QUOTES_STATE;  
                    tmp_seg = createWordSeg(start_seg, tmp, type);
                    break;
                }
                else if (*tmp == '"') 
                {
                    tmp_seg = createWordSeg(start_seg, --tmp, type);
                    tmp++;
                    State = NORMAL_STATE;
                }
                else 
                {
                    fprintf(stderr, "error: missing second \"\n");
                    return NULL;
                };

            case ESCAPE_STATE:
                if (old_State == DOUBLE_QUOTES_STATE) tmp = unescape_for_double_quotes(tmp);
                else tmp = unescape(tmp);
                tmp_seg = createWordSeg(start_seg, tmp, type);
                if (old_State == DOUBLE_QUOTES_STATE) {old_State = NORMAL_STATE; State = DOUBLE_QUOTES_STATE;}
                else State = NORMAL_STATE;
                break;
        }

        segments[i] = tmp_seg;
    }
    segments[i] = NULL;
    word *w = malloc(sizeof(word));
    if (w == NULL)
    {
        fprintf(stderr, "error: non malloc in getWord\n");
        return NULL;
    }
    w->segments = segments;
    return w;
}

seg_type
checkSegType(string s)
{
    switch (*s) 
    {
        case '\'': return SEG_SINGLE_QUOTES;
        case '$': 
            if (*(s + 1) && *(s + 1) == '(') {
                if (*(s + 2) && *(s + 2) == '(') return SEG_ARITH;
                else return SEG_CMDSUB;
            }
            else if (*(s + 1) && *(s + 1) == '`') return SEG_CMDSUB_BACKTICK;
            else return SEG_PARAM;
        case '~': return SEG_TILDE;
        case '"': return SEG_DOUBLE_QUOTES;
        case '\\': return SEG_ESCAPED;
    }
    return SEG_LITERAL;
}

string 
checkWordNormalState(string s)
{
    string tmp = s;
    for (; *tmp; tmp++)
    {
        switch (*tmp) 
        {
            case '\'':
                return tmp;
            case '"':
                return tmp;
            case '`':
                return tmp;
            case '\\':
                return tmp;
            case '$':
                if (s != tmp) return tmp;
                break;
            case '~':
                if (s != tmp) return tmp;
                return ++tmp;
        }
    }
    return tmp;
}

string
unescape(string s)
{
    memmove(s, s + 1, strlen((const char *)s));
    return ++s;
}

string
unescape_for_double_quotes(string s)
{
    switch (*(s + 1)) 
    {
        case '$': unescape(s); break;
        case '`': unescape(s); break;
        case '\\': unescape(s); break;
        case '"': unescape(s); break;
        default: break;
    }
    return ++s;
}

string checkWordSEG_CMDSUB(c_string s);
string checkWordSEG_CMDSUB_BACKTICK(c_string s);
string checkWordSEG_ARITH(c_string s);

string
checkWordSingleQuotesState(string s, seg_type type)
{
    string tmp = s;
    if (type == SEG_CMDSUB) return checkWordSEG_CMDSUB(tmp);
    else if (type == SEG_CMDSUB_BACKTICK) return checkWordSEG_CMDSUB_BACKTICK(tmp);
    else if (type == SEG_ARITH) return checkWordSEG_ARITH(tmp);
    else
        for (;*tmp; tmp++) {if (*tmp == '\'') return tmp;}

    fprintf(stderr, "error: missing second ', ), other ))\n");
    return NULL;
}

string 
checkWordSEG_CMDSUB(c_string s)
{
    c_string tmp = s;
    int count_paar = 1;
    for (;*tmp; tmp++) 
    {
        if (*tmp == '(') count_paar++;
        else if (*tmp == ')') {count_paar--; if (count_paar == 0) return (string)tmp;}
    }
    return NULL;

}

string
checkWordSEG_CMDSUB_BACKTICK(c_string s)
{
    c_string tmp = s;
    for (; *tmp; tmp++)
    {
        if (*tmp == '`') return (string)tmp;
        else if (*tmp == '\\') 
        {
            char next_c = *(tmp + 1);
            if (next_c == '$' || next_c == '`' || next_c == '\\') memmove((char *)tmp, tmp + 1, strlen((const char *)tmp));
        }
    }
    return NULL;
}

string 
checkWordSEG_ARITH(c_string s)
{
    int count_paar = 2;
    for (; *s; s++)
    {
        if (*s =='(') count_paar++;
        else if (*s == ')')
        {
            count_paar--;
            if (count_paar == 1 && *(s + 1) == ')') return (string)s;
        }
    }
    return NULL;
}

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