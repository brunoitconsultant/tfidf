#include <math.h>
#include "utils.h"
#include "token.h"

float       token[MAX_DOCS][MAX_TERMS][SCHEMA] = { { { '\0' } } };
static void tf(float token[][SCHEMA]);
static void hashing(char content[MAX_CHARS], float token[][SCHEMA]);

int extract(char content[MAX_CHARS], unsigned short doc){
    unsigned char chr, prev = '\0';
    unsigned int seq = 0;
    for(unsigned int i = 0; ((chr = content[i]) != '\0'); i++){
        if(
            ((chr >= 'A' && chr <= 'Z') || (chr >= 'a' && chr <= 'z') || (chr >= '0' && chr <= '9'))
            && ((prev < '0' || (prev > '9' && prev < 'A') || ((prev > 'Z' && prev < 'a') && prev > 'z')))
        ){
            if(seq < (MAX_TERMS - 1)){
                token[doc][seq][DOC]            = doc;
                token[doc][seq][TOKEN]          = seq;
                token[doc][seq][BYTE_OFFSET]    = i;
                token[doc][seq][LENGTH]         = 1;
                token[doc][seq][CNT]            = 0;
                seq++;
            }else break;
        }else if ((chr >= 'A' && chr <= 'Z') || (chr >= 'a' && chr <= 'z') || (chr >= '0' && chr <= '9')) token[doc][seq-1][LENGTH]++;
        prev = chr;
    }
    token[doc][seq][LENGTH] = '\0';
    hashing(content, token[doc]);
    tf(token[doc]);
    return 0;
}

static void hashing(char content[MAX_CHARS], float token[][SCHEMA]){ 
    for(unsigned int t = 0; t < MAX_TERMS && token[t][LENGTH] != '\0'; t++){
        char word[100] = { '\0' };
        unsigned short chr = 0;
        for(unsigned int c = token[t][BYTE_OFFSET]; c < (token[t][BYTE_OFFSET] + token[t][LENGTH]); c++) word[chr++] = content[c];
        token[t][HASH] = djb2(word);
    }
}

static void tf(float token[][SCHEMA]){ 
    unsigned int max = 0;
    for(unsigned int t = 0; t < (MAX_TERMS - 1) && token[t][LENGTH] != '\0'; t++) max++;
    for(unsigned int t = 0; t < max; t++){
        for(unsigned int i = 0; i < max; i++) if(token[t][HASH] == token[i][HASH]) token[t][CNT]++;
        token[t][DOC_TOKENS] = max;
        token[t][TF] = token[t][CNT] / max;
    }
}

void compute_idf(float token[MAX_DOCS][MAX_TERMS][SCHEMA]){

    int nr_docs = 0; 
    int unique_docs[MAX_DOCS] = { '\0' };
    for(unsigned short doc = 0; doc < MAX_DOCS; doc++){    
        for(unsigned int t = 0; t < (MAX_TERMS - 1) && token[doc][t][LENGTH] != '\0'; t++){
            char tdoc[100] = { '\0' };
            itoa(token[doc][t][DOC], tdoc);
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
        for(unsigned int t = 0; t < (MAX_TERMS - 1) && token[doc][t][LENGTH] != '\0'; t++){

            char tdoc[100] = { '\0' };
            itoa(token[doc][t][DOC], tdoc);
            unsigned int hash = djb2(tdoc);

            char tkey  [50]    = { '\0' }; 
            char thash [50]    = { '\0' };
            itoa(token[doc][t][DOC], tkey);
            concat((char[]){ '_', '\0' }, tkey);
            itoa(token[doc][t][HASH], thash);
            concat(thash, tkey);

            hash = djb2(tkey);    

            unsigned short id = (hash % 500);
            while(unique_term_docs[id][0] > 0 && unique_term_docs[id][1] != token[doc][t][HASH]){ id++; }

            unique_term_docs[id][0] = hash;
            unique_term_docs[id][1] = token[doc][t][HASH];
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
        for(unsigned int t = 0; t < (MAX_TERMS - 1) && token[doc][t][LENGTH] != '\0'; t++){
            unsigned int bk_cnt = 0;
            for(unsigned int i = 0; i < 500; i++){ 
                if(unique_docs_by_term[i][0] == token[doc][t][HASH]) { 
                    bk_cnt = unique_docs_by_term[i][1];
                    break; 
                } 
            } 
            token[doc][t][DOC_FREQ] = bk_cnt;
            token[doc][t][DOC_CNT] = nr_docs;
            token[doc][t][IDF] = log(token[doc][t][DOC_CNT] / token[doc][t][DOC_FREQ]);
            token[doc][t][TFIDF] = token[doc][t][TF] * token[doc][t][IDF];
        }
    }
}
