#include <stdio.h>
#include "ui.h"
#include "tfidf.h"

char menu(void);

int main(void) {
    char choice;

    while(1){
        choice = menu();
        if      (   choice     == M_EXIT    )   return 0;
        else if (
                    choice     == M_DOC_1 
                    || choice  == M_DOC_2 
                    || choice  == M_DOC_3){ 
                                                upload          (choice); show_tfidf(token, document);}
        else if (   choice     == M_STATS   )   show_stats      (document);
        else if (   choice     == M_DOCS    )   show_documents  (document);
        else if (   choice     == M_TFIDF   )   show_tfidf      (token, document);
        else                                    return 999;
    }
}

char menu(void){
    char t, choice;
    show_menu();
    while((t = getchar()) != '\n') { choice = t; printf("\033[1A\r\033[K"); }
    return choice;
}
