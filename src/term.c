#include <math.h>
#include "utils.h"
#include "term.h"

float term[MAX_DOCS][MAX_TERMS][TERM_ATT] = { { { '\0' } } };
static void tf(float term[][TERM_ATT]);
static void hashing(char content[MAX_CHARS], float term[][TERM_ATT]);

int extract(char content[MAX_CHARS], unsigned short doc){
    unsigned char chr, prev = '\0';
    unsigned int seq = 0;
    for(unsigned int i = 0; ((chr = content[i]) != '\0'); i++){
        if(
            ((chr >= 'A' && chr <= 'Z') || (chr >= 'a' && chr <= 'z') || (chr >= '0' && chr <= '9'))
            && ((prev < '0' || (prev > '9' && prev < 'A') || ((prev > 'Z' && prev < 'a') && prev > 'z')))
        ){
            if(seq < (MAX_TERMS - 1)){
                term[doc][seq][TERM_DOC]        = doc;
                term[doc][seq][TERM_SEQ]        = seq;
                term[doc][seq][TERM_START]      = i;
                term[doc][seq][TERM_LENGTH]     = 1;
                term[doc][seq][TERM_CNT]        = 0;
                seq++;
            }else break;
        }else if ((chr >= 'A' && chr <= 'Z') || (chr >= 'a' && chr <= 'z') || (chr >= '0' && chr <= '9')) term[doc][seq-1][TERM_LENGTH]++;
        prev = chr;
    }
    term[doc][seq][TERM_LENGTH] = '\0';
    hashing(content, term[doc]);
    tf(term[doc]);
    return 0;
}

static void hashing(char content[MAX_CHARS], float term[][TERM_ATT]){ 
    for(unsigned int t = 0; t < MAX_TERMS && term[t][TERM_LENGTH] != '\0'; t++){
        char word[100] = { '\0' };
        unsigned short chr = 0;
        for(unsigned int c = term[t][TERM_START]; c < (term[t][TERM_START] + term[t][TERM_LENGTH]); c++) word[chr++] = content[c];
        term[t][TERM_HASH] = djb2(word);
    }
}

static void tf(float term[][TERM_ATT]){ 
    unsigned int max = 0;
    for(unsigned int t = 0; t < (MAX_TERMS - 1) && term[t][TERM_LENGTH] != '\0'; t++) max++;
    for(unsigned int t = 0; t < max; t++){
        for(unsigned int i = 0; i < max; i++) if(term[t][TERM_HASH] == term[i][TERM_HASH]) term[t][TERM_CNT]++;
        term[t][TERM_DOC_CNT] = max;
        term[t][TERM_TF] = term[t][TERM_CNT] / max;
    }
}

void compute_idf(float term[MAX_DOCS][MAX_TERMS][TERM_ATT]){

    int nr_docs = 0; 
    int unique_docs[MAX_DOCS] = { '\0' };
    for(unsigned short doc = 0; doc < MAX_DOCS; doc++){    
        for(unsigned int t = 0; t < (MAX_TERMS - 1) && term[doc][t][TERM_LENGTH] != '\0'; t++){
            char tdoc[100] = { '\0' };
            itoa(term[doc][t][TERM_DOC], tdoc);
            unsigned int hash = djb2(tdoc);
            unique_docs[hash % MAX_DOCS] = hash;        
        }
    } 
    for(unsigned short doc = 0; doc < MAX_DOCS; doc++){
        if(unique_docs[doc] != '\0') nr_docs++;
    }

    unsigned int unique_term_docs[500][3] = { { '\0' } };
    unsigned int unique_docs_by_term[500][2] = { { '\0' } };
   
    for(unsigned short doc = 0; doc < MAX_DOCS; doc++){    
        for(unsigned int t = 0; t < (MAX_TERMS - 1) && term[doc][t][TERM_LENGTH] != '\0'; t++){

            char tdoc[100] = { '\0' };
            itoa(term[doc][t][TERM_DOC], tdoc);
            unsigned int hash = djb2(tdoc);

            char tkey  [50]    = { '\0' }; 
            char thash [50]    = { '\0' };
            itoa(term[doc][t][TERM_DOC], tkey);
            concat((char[]){ '_', '\0' }, tkey);
            itoa(term[doc][t][TERM_HASH], thash);
            concat(thash, tkey);

            hash = djb2(tkey);    

            unsigned short id = (hash % 500);
            while(unique_term_docs[id][0] > 0 && unique_term_docs[id][1] != term[doc][t][TERM_HASH]){ id++; }

            unique_term_docs[id][0] = hash;
            unique_term_docs[id][1] = term[doc][t][TERM_HASH];
            unique_term_docs[id][2]++;
        }
    }

    for(unsigned int i = 0; i < 500; i++){
        if(unique_term_docs[i][0] != '\0'){
            
            unsigned short id = (unique_term_docs[i][1] % 500);
            while(unique_docs_by_term[id][0] > 0 && unique_docs_by_term[id][0] != unique_term_docs[i][1]){ id++; }

            unique_docs_by_term[id][0] = unique_term_docs[i][1];
            unique_docs_by_term[id][1]++;
        }
    }
   
    for(unsigned short doc = 0; doc < MAX_DOCS; doc++){
        for(unsigned int t = 0; t < (MAX_TERMS - 1) && term[doc][t][TERM_LENGTH] != '\0'; t++){
            unsigned int bk_cnt = 0;
            for(unsigned int i = 0; i < 500; i++){ 
                if(unique_docs_by_term[i][0] == term[doc][t][TERM_HASH]) { 
                    bk_cnt = unique_docs_by_term[i][1];
                    break; 
                } 
            } 
            term[doc][t][TERM_BOOK_CNT] = bk_cnt;
            term[doc][t][TERM_DOC_ALL] = nr_docs;
            term[doc][t][TERM_IDF] = log(term[doc][t][TERM_DOC_ALL] / term[doc][t][TERM_BOOK_CNT]);
            term[doc][t][TERM_TFIDF] = term[doc][t][TERM_TF] * term[doc][t][TERM_IDF];
        }
    }
}
