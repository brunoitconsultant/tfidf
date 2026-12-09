#ifndef UI_H
#define UI_H
#include "common.h"
#include "tfidf.h"

enum menu {
    M_SHOW              = '0'
    , M_DOC_1           = '1'
    , M_DOC_2           = '2'
    , M_DOC_3           = '3'
    , M_STATS           = '4'
    , M_DOCS            = '5'
    , M_TFIDF           = '6'
    , M_EXIT            = '9'
};

c8 menu                 ();
void read               (c8     output      [MAX_DOC_BUFFER]                                                            );
void show_documents     (c8     documents   [MAX_DOCS][MAX_DOC_BUFFER]                                                  );
void show_stats         (c8     documents   [MAX_DOCS][MAX_DOC_BUFFER]                                                  );
void show_tfidf         (f32    tokens      [MAX_DOCS][MAX_DOC_TOKENS][SCHEMA], c8 document[MAX_DOCS][MAX_DOC_BUFFER]   );
#endif
