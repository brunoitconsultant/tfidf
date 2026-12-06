#ifndef TFIDF_H
#define TFIDF_H
#include "common.h"

#define MAX_DOCS            3
#define MAX_DOC_BUFFER      150000000
#define MAX_DOC_TOKENS      20000000

enum token {
    TOKEN                   = 0         // Token:   (auto) sequence ID
    , BYTE_OFFSET           = 1         // Token:   starts at position
    , LENGTH                = 2         // Token:   length
    , HASH                  = 3         // Token:   hash (djb2)
    , CNT                   = 4         // Token:   count repeates in Document
    , TF                    = 5         // Token:   Term Frequency
    , IDF                   = 6         // Token:   Inverse Document Frequency
    , TFIDF                 = 7         // Token:   Term Frequency / Inverse Document Frequency
    , DOC                   = 8         // Doc:     (auto) sequence ID
    , DOC_TOKENS            = 9         // Doc:     count tokens
    , DOC_CNT               = 10        // Doc:     Corp (count documents)
    , DOC_FREQ              = 11        // Doc:     count documents a Token appears in
    , SCHEMA                = 12        //          # Fields
};

extern c8                   document    [MAX_DOCS][MAX_DOC_BUFFER];
extern f32                  token       [MAX_DOCS][MAX_DOC_TOKENS][SCHEMA];
void                        upload      (c8 input[MAX_DOC_BUFFER], u16 id           );
void                        idf         (f32 token[MAX_DOCS][MAX_DOC_TOKENS][SCHEMA]);
#endif
