#include "djb2.h"
#include "term.h"

float term[MAX_DOCS][MAX_TERMS][TERM_ATT] = { { { '\0' } } };
static void tf(float term[][TERM_ATT]);
static void hashing(unsigned char content[MAX_CHARS], float term[][TERM_ATT]);

int extract(unsigned char content[MAX_CHARS], unsigned short doc){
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

static void hashing(unsigned char content[MAX_CHARS], float term[][TERM_ATT]){ 
    for(unsigned int t = 0; t < MAX_TERMS && term[t][TERM_LENGTH] != '\0'; t++){
        unsigned char word[100] = { '\0' };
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
        term[t][TERM_FREQ] = term[t][TERM_CNT] / max;
    }
}

void compute_idf(float term[MAX_DOCS][MAX_TERMS][TERM_ATT]){
    unsigned short docs = 0;
    short doc = -1;
    for(unsigned int d = 0; d < MAX_DOCS && term[d][0][TERM_LENGTH] != '\0'; d++){
        for(unsigned int t = 0; t < MAX_TERMS && term[d][t][TERM_LENGTH] != '\0'; t++){
            if(term[d][t][TERM_DOC] != doc){
                docs++;
                doc = term[d][t][TERM_DOC];
            }
            
            char doc[10], seq[10], key[20];
            itoa(term[d][t][TERM_DOC], doc);
            itoa(term[d][t][TERM_SEQ], seq);
            
            concat(doc, seq, key);
        }
    }    
}
