#include <math.h>
#include "tfidf.h"

c8              document    [MAX_DOCS][MAX_DOC_BUFFER] = { { '\0' } };
f32             token       [MAX_DOCS][MAX_DOC_TOKENS][SCHEMA] = { { { '\0' } } };
static u16      extract     (c8 content[MAX_DOC_BUFFER], u16 doc);
static void     hashing     (c8 content[MAX_DOC_BUFFER], f32 token[MAX_DOC_TOKENS][SCHEMA]);
static void     tf          (f32 token[MAX_DOC_TOKENS][SCHEMA]);
static void     compute_idf (f32 token[MAX_DOCS][MAX_DOC_TOKENS][SCHEMA]);

void upload(c8 input[MAX_DOC_BUFFER], u16 id){
    u32 i = 0;
    for(; i < MAX_DOC_BUFFER && input[i] != '\0'; i++) document[id][i] = input[i];
    document[id][++i] = '\0';
    extract     (document[id], id);
    compute_idf (token);
}

static u16 extract(c8 content[MAX_DOC_BUFFER], u16 doc){
    c8 chr, prev = '\0';
    u32 seq = 0;
    for(u32 i = 0; ((chr = content[i]) != '\0'); i++){
        if(
            ((chr >= 'A' && chr <= 'Z') || (chr >= 'a' && chr <= 'z') || (chr >= '0' && chr <= '9'))
            && ((prev < '0' || (prev > '9' && prev < 'A') || ((prev > 'Z' && prev < 'a') && prev > 'z')))
        ){
            if(seq < (MAX_DOC_TOKENS - 1)){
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

static void hashing(c8 content[MAX_DOC_BUFFER], f32 token[MAX_DOC_TOKENS][SCHEMA]){ 
    for(u32 t = 0; t < MAX_DOC_TOKENS && token[t][LENGTH] != '\0'; t++){
        c8 word[100] = { '\0' };
        u16 chr = 0;
        for(u32 c = token[t][BYTE_OFFSET]; c < (token[t][BYTE_OFFSET] + token[t][LENGTH]); c++) word[chr++] = content[c];
        token[t][HASH] = djb2(word, 65000);
    }
}

static void tf(f32 token[MAX_DOC_TOKENS][SCHEMA]){ 
    u32 max = 0;
    for(u32 t = 0; t < (MAX_DOC_BUFFER - 1) && token[t][LENGTH] != '\0'; t++) max++;
    for(u32 t = 0; t < max; t++){
        for(u32 i = 0; i < max; i++) if(token[t][HASH] == token[i][HASH]) token[t][CNT]++;
        token[t][DOC_TOKENS] = max;
        token[t][TF] = token[t][CNT] / max;
    }
}

static void compute_idf(f32 token[MAX_DOCS][MAX_DOC_TOKENS][SCHEMA]){
    u16 nr_docs = 0; 
    u16 unique_docs[MAX_DOCS] = { '\0' };
    for(u16 doc = 0; doc < MAX_DOCS; doc++){    
        for(u32 t = 0; t < (MAX_DOC_TOKENS - 1) && token[doc][t][LENGTH] != '\0'; t++){
            c8 tdoc[100] = { '\0' };
            itoa(token[doc][t][DOC], tdoc);
            u32 hash = djb2(tdoc, 65000);
            unique_docs[hash % MAX_DOCS] = hash;
        }
    } 
    for(u16 doc = 0; doc < MAX_DOCS; doc++){
        if(unique_docs[doc] != '\0') nr_docs++;
    }

    u32 unique_term_docs[500][3] = { { '\0' } };
    u32 unique_docs_by_term[500][2] = { { '\0' } };
   
    for(u16 doc = 0; doc < MAX_DOCS; doc++){    
        for(u32 t = 0; t < (MAX_DOC_TOKENS - 1) && token[doc][t][LENGTH] != '\0'; t++){

            c8 tdoc[100] = { '\0' };
            itoa(token[doc][t][DOC], tdoc);
            u32 hash = djb2(tdoc, 65000);

            c8 tkey  [50]    = { '\0' }; 
            c8 thash [50]    = { '\0' };
            itoa(token[doc][t][DOC], tkey);
            concat((c8[]){ '_', '\0' }, tkey, 65000);
            itoa(token[doc][t][HASH], thash);
            concat(thash, tkey, 65000);

            hash = djb2(tkey, 65000); 

            u16 id = (hash % 500);
            while(unique_term_docs[id][0] > 0 && unique_term_docs[id][1] != token[doc][t][HASH]){ id++; }

            unique_term_docs[id][0] = hash;
            unique_term_docs[id][1] = token[doc][t][HASH];
            unique_term_docs[id][2]++;
        }
    }

    for(u32 i = 0; i < 500; i++){
        if(unique_term_docs[i][0] != '\0'){
            
            u16 id = (unique_term_docs[i][1] % 500);
            while(unique_docs_by_term[id][0] > 0 && unique_docs_by_term[id][0] != unique_term_docs[i][1]){ id++; }

            unique_docs_by_term[id][0] = unique_term_docs[i][1];
            unique_docs_by_term[id][1]++;
        }
    }
   
    for(u16 doc = 0; doc < MAX_DOCS; doc++){
        for(u32 t = 0; t < (MAX_DOC_TOKENS - 1) && token[doc][t][LENGTH] != '\0'; t++){
            u32 bk_cnt = 0;
            for(u32 i = 0; i < 500; i++){ 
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
