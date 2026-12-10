#include "common.h"
#include "tfidf.h"
#include "ui.h"

static u8 data[MAX_DOC_BUFFER];

s32 main(void) {
    while(1){
        c8      choice = menu();
        if      (   choice     == M_EXIT    )   return 0;
        else if (
                    choice      == M_DOC_1 
                    || choice   == M_DOC_2 
                    || choice   == M_DOC_3   ){ 
                                                read            (data);     
                                                upload          (data, choice - '1'); 
                                                show_stats      (document);}
        else if (   choice     == M_STATS   )   show_stats      (document);
        else if (   choice     == M_DOCS    )   show_documents  (document);
        else if (   choice     == M_TFIDF   ){ 
                                                idf             (token); 
                                                show_tfidf      (token, document);}
        else                                    return 999;
    }
}

