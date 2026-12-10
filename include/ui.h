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
void write              (u8         *doc                                                                );
void show_docs          (const u8   (*docs)[MAX_DOC_BUFFER]                                             );
void show_stats         (const u8   (*docs)[MAX_DOC_BUFFER]                                             );
void show_tfidf         (const f32  (*tokens)[MAX_DOC_TOKENS][SCHEMA], const u8 (*docs)[MAX_DOC_BUFFER] );
#endif
