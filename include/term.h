#ifndef TERM_H
#define TERM_H

#include "config.h"
#include "utils.h"

enum schema {
    TERM_DOC            = 0
    ,TERM_SEQ           = 1
    ,TERM_START         = 2
    ,TERM_LENGTH        = 3
    ,TERM_HASH          = 4
    ,TERM_CNT           = 5
    ,TERM_DOC_CNT       = 6
    ,TERM_TF            = 7
    ,TERM_DOC_ALL       = 8
    ,TERM_BOOK_CNT      = 9
    ,TERM_IDF           = 10
    ,TERM_TFIDF         = 11
    ,TERM_ATT           = 12
};

extern float term[MAX_DOCS][MAX_TERMS][TERM_ATT];
int extract         (char content[MAX_CHARS], unsigned short doc);
void compute_idf    (float term[MAX_DOCS][MAX_TERMS][TERM_ATT]);
#endif
