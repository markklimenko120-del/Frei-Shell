#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "utils.h"
#include "worder.h"

typedef enum {
    NORMAL_STATE, //NS
    SINGLE_QUOTES_STATE, //SQS
    DOUBLE_QUOTES_STATE, //DQS
    ESCAPE_STATE, //ES
} state;

seg_type checkSegType(c_string s);
string skipMetaSymb(c_string s, seg_type type, state *State);
string checkWordNormalState(c_string s);
string handleCaseNS(string *start_seg, seg_type type, string buf, word_seg **dest);
string handleCaseSQS(string *start_seg, seg_type type, string buf, word_seg **dest);
string handleCaseDQS(string *start_seg, seg_type type, string buf, word_seg **dest, state *oldState);
string handleCaseES(string *start_seg, seg_type type, string buf, word_seg **dest, state *oldState);
string createWordSeg(c_string start_seg, c_string end_seg, seg_type type, string buf, word_seg **dest);
string checkWordSingleQuotesState(string s, seg_type type);
string checkWordSEG_CMDSUB(c_string s);
string checkWordSEG_CMDSUB_BACKTICK(c_string s);
string checkWordSEG_ARITH(c_string s);
string checkWordDoubleQuotesState(c_string s);
string unescape(string s);
string unescape_for_double_quotes(string s);

word *
getWord(string tkn)
{
    state State = NORMAL_STATE;
    state oldState = NORMAL_STATE;

    string start_seg = tkn;
    seg_type type;
    size_t count_seg;

    word_seg **segments;
    if ((segments = sh_malloc(sizeof(word_seg *) * 50)) == NULL) return NULL; //TODO(markklimenko120-del) Сделать расширение segments!!!!

    string buf;
    if ((buf = sh_malloc(strlen((const char *)tkn) + 1)) == NULL) return NULL;
    string current_buf_p = buf;

    for (count_seg = 0; *start_seg; count_seg++)
    {
        type = checkSegType(start_seg);
        start_seg = skipMetaSymb(start_seg, type, &State);

        switch (State) 
        {
            case NORMAL_STATE: 
                current_buf_p = handleCaseNS(&start_seg, type, current_buf_p, &(segments[count_seg]));
                break;
            case SINGLE_QUOTES_STATE: 
                current_buf_p = handleCaseSQS(&start_seg, type, current_buf_p, &(segments[count_seg]));
                State = NORMAL_STATE;
                break;
            case DOUBLE_QUOTES_STATE: 
                current_buf_p = handleCaseDQS(&start_seg, type, current_buf_p, &(segments[count_seg]), &oldState);
                State = NORMAL_STATE;
                break;
            case ESCAPE_STATE: 
                if (oldState == DOUBLE_QUOTES_STATE) State = DOUBLE_QUOTES_STATE;
                else State = NORMAL_STATE;
                current_buf_p = handleCaseES(&start_seg, type, current_buf_p, &(segments[count_seg]), &oldState);
                break;
        }
    }
    segments[count_seg] = NULL;
    word *w;
    if ((w = sh_malloc(sizeof(word))) == NULL) return NULL;
    w->segments = segments;
    return w;
}

seg_type
checkSegType(c_string s)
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
skipMetaSymb(c_string s, seg_type type, state *State)
{
    switch (type) 
    {
        case SEG_SINGLE_QUOTES: s++; *State = SINGLE_QUOTES_STATE; break;
        case SEG_CMDSUB: s += 2; *State = SINGLE_QUOTES_STATE; break;
        case SEG_CMDSUB_BACKTICK: s += 2; *State = SINGLE_QUOTES_STATE; break;
        case SEG_ARITH: s += 3; *State = SINGLE_QUOTES_STATE; break;
        case SEG_DOUBLE_QUOTES: s++; *State = DOUBLE_QUOTES_STATE; break;
        case SEG_ESCAPED: *State = ESCAPE_STATE; break;
        case SEG_LITERAL: break;
        case SEG_TILDE: break;
        case SEG_PARAM: break;
    }    
    return (string)s;
}

string 
handleCaseNS(string *start_seg, seg_type type, string buf, word_seg **dest)
{
    c_string end_seg = checkWordNormalState(*start_seg);
    buf = createWordSeg(*start_seg, end_seg, type, buf, dest);
    *start_seg = (string)end_seg;
    return buf;
}

string 
checkWordNormalState(c_string s)
{
    c_string tmp = s;
    for (; *tmp; tmp++)
    {
        switch (*tmp) 
        {
            case '\'':
                return (string)tmp;
            case '"':
                return (string)tmp;
            case '`':
                return (string)tmp;
            case '\\':
                return (string)tmp;
            case '$':
                if (s != tmp) return (string)tmp;
                break;
            case '~':
                if (s != tmp) return (string)tmp;
                ++tmp;
                return (string)tmp;
        }
    }
    return (string)tmp;
}

string 
handleCaseSQS(string *start_seg, seg_type type, string buf, word_seg **dest)
{
    c_string end_seg = checkWordSingleQuotesState(*start_seg, type);
    if (end_seg == NULL) return NULL;
    buf = createWordSeg(*start_seg, end_seg, type, buf, dest);
    *start_seg = (string)end_seg + 1;
    return buf;
}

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
handleCaseDQS(string *start_seg, seg_type type, string buf, word_seg **dest, state *oldState)
{
    c_string end_seg = checkWordDoubleQuotesState(*start_seg);
    if (*end_seg == '$' || *end_seg == '`' || *end_seg == '\\')
    {
        *oldState = DOUBLE_QUOTES_STATE;
        buf = createWordSeg(*start_seg, end_seg, type, buf, dest);
        *start_seg = (string)end_seg;
    }
    else if (*end_seg == '"')
    {
        buf = createWordSeg(*start_seg, end_seg - 1, type, buf, dest);
        *start_seg = (string)(end_seg + 1);
    }
    else 
    {
        fprintf(stderr, "error: missing second \"\n");
        return NULL;
    }
    return buf;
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

string 
handleCaseES(string *start_seg, seg_type type, string buf, word_seg **dest, state *oldState)
{
    string end_seg;
    if (*oldState == DOUBLE_QUOTES_STATE) 
    { 
        end_seg = unescape_for_double_quotes(*start_seg);
        *oldState = NORMAL_STATE;
    }
    else end_seg = unescape(*start_seg);

    buf = createWordSeg(*start_seg, end_seg, type, buf, dest);
    *start_seg = (string)end_seg;
    return buf;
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

string 
createWordSeg(c_string start_seg, c_string end_seg, seg_type type, string buf, word_seg **dest)
{
    size_t len = end_seg - start_seg;
    memcpy(buf, start_seg, len);
    
    word_seg *seg;
    if ((seg = sh_malloc(sizeof(word_seg))) == NULL) return NULL;
    seg->seg_type = type;
    seg->text = buf;
    seg->len = len;

    *dest = seg;
    return (buf + len + 1);
}