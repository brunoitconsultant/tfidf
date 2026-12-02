#include <stdio.h>
#include "config.h"
#include "display.h"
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
                                                upload              (choice); display_tfidf(token, document);}
        else if (   choice     == M_STATS   )   display_stats       (document);
        else if (   choice     == M_DOCS    )   display_documents   (document);
        else if (   choice     == M_TFIDF   )   display_tfidf       (token, document);
        else                                    return 999;
    }
}

char menu(void){
    char t, choice;
    display_menu();
    while((t = getchar()) != '\n') { choice = t; printf(T_ERASE_LINE_ABOVE); }
    return choice;
}
