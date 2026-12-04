#include "ui.h"
#include "tfidf.h"

int main(void) {
    char data[1000];
    char choice;

    while(1){
        choice = menu();
        if      (   choice     == M_EXIT    )   return 0;
        else if (
                    choice     == M_DOC_1 
                    || choice  == M_DOC_2 
                    || choice  == M_DOC_3){ 
                                                read_document   (data);     upload(data, choice); show_tfidf(token, document);}
        else if (   choice     == M_STATS   )   show_stats      (document);
        else if (   choice     == M_DOCS    )   show_documents  (document);
        else if (   choice     == M_TFIDF   )   show_tfidf      (token, document);
        else                                    return 999;
    }
}

