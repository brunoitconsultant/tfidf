#ifndef TOKEN_H
#define TOKEN_H

#include "config.h"
#include "utils.h"

enum token {
    SCHEMA              = 12    // Nr. Fields
    
    , TOKEN             = 0     // Token: (auto) sequence ID
    , BYTE_OFFSET       = 1     // Token: starts at position
    , LENGTH            = 2     // Token: length
    , HASH              = 3     // Token: hash (djb2)
    , CNT               = 4     // Token: count repeates in Document
    , TF                = 5     // Token: Term Frequency
    , IDF               = 6     // Token: Inverse Document Frequency
    , TFIDF             = 7     // Token: Term Frequency / Inverse Document Frequency
   
    , DOC               = 8     // Document: (auto) sequence ID
    , DOC_TOKENS        = 9     // Document: count tokens
    , DOC_CNT           = 10    // Document: Corp (count documents)
    , DOC_FREQ          = 11    // Document: count documents a Token appears in
};

extern float token[MAX_DOCS][MAX_TERMS][SCHEMA];
int extract         (char content[MAX_CHARS], unsigned short doc);
void compute_idf    (float token[MAX_DOCS][MAX_TERMS][SCHEMA]);
#endif
