#include <math.h>
#include "tfidf.h"

c8              document        [MAX_DOCS][MAX_DOC_BUFFER]          = { { '\0' }        };
f32             token           [MAX_DOCS][MAX_DOC_TOKENS][SCHEMA]  = { { { '\0' } }    };
static void     tf              (c8 data[MAX_DOC_BUFFER],           u16 docid           );
static void     idf             (f32 token[MAX_DOCS][MAX_DOC_TOKENS][SCHEMA]            );

void upload(c8 data[MAX_DOC_BUFFER], u16 docid){
    u32 i;
    for(i = 0; i < MAX_DOC_BUFFER && data[i] != '\0'; i++) document[docid][i] = data[i];
    document[docid][++i] = '\0';
    tf      (document[docid], docid);    
    idf     (token);
}

static void tf(c8 data[MAX_DOC_BUFFER], u16 docid){
    c8 chr, prev = '\0';
    u32 cnt = 0;
    for(u32 i = 0; ((chr = data[i]) != '\0'); i++){
        if(
            ((chr >= 'A' && chr <= 'Z') || (chr >= 'a' && chr <= 'z') || (chr >= '0' && chr <= '9'))
            && ((prev < '0' || (prev > '9' && prev < 'A') || ((prev > 'Z' && prev < 'a') && prev > 'z')))
        ){
            if(cnt < (MAX_DOC_TOKENS - 1)){
                token[docid][cnt][DOC]          = docid;
                token[docid][cnt][TOKEN]        = cnt;
                token[docid][cnt][BYTE_OFFSET]  = i;
                token[docid][cnt][LENGTH]       = 1;
                token[docid][cnt][CNT]          = 0;
                cnt++;
            }else break;
        }else if ((chr >= 'A' && chr <= 'Z') || (chr >= 'a' && chr <= 'z') || (chr >= '0' && chr <= '9')) token[docid][cnt-1][LENGTH]++;
        prev = chr;
    }
    token[docid][cnt][LENGTH] = '\0';
    for(u32 i = 0; token[docid][i][LENGTH] != '\0'; i++){
        c8 word[100] = { '\0' }; u16 chr = 0;
        for(u32 c = token[docid][i][BYTE_OFFSET]; c < (token[docid][i][BYTE_OFFSET] + token[docid][i][LENGTH]); c++) word[chr++] = data[c];
        token[docid][i][HASH] = djb2(word, 65000);
        token[docid][i][DOC_TOKENS] = cnt;
    }
    for(u32 t = 0; t < token[docid][t][DOC_TOKENS]; t++)
        for(u32 i = 0; i < token[docid][t][DOC_TOKENS]; i++)
            if(token[docid][t][HASH] == token[docid][i][HASH]){
                token[docid][t][CNT]++;
                token[docid][t][TF] = token[docid][t][CNT] / token[docid][t][DOC_TOKENS];
            }
}

static void idf(f32 token[MAX_DOCS][MAX_DOC_TOKENS][SCHEMA]){
    u16 nr_docs = 0; 
    u16 unique_docs[MAX_DOCS] = { '\0' };
    for(u16 doc = 0; doc < MAX_DOCS; doc++){    
        for(u32 t = 0; token[doc][t][LENGTH] != '\0'; t++){
            c8 tdoc[100] = { '\0' };
            itoa(token[doc][t][DOC], tdoc);
            u32 hash = djb2(tdoc, 65000);
            unique_docs[hash % MAX_DOCS] = hash;
        }
    } 
    for(u16 doc = 0; doc < MAX_DOCS; doc++) if(unique_docs[doc] != '\0') nr_docs++;

    u32 unique_term_docs[500][3] = { { '\0' } };
    u32 unique_docs_by_term[500][2] = { { '\0' } };
   
    for(u16 doc = 0; doc < MAX_DOCS; doc++){    
        for(u32 t = 0; token[doc][t][LENGTH] != '\0'; t++){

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
        for(u32 t = 0; token[doc][t][LENGTH] != '\0'; t++){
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
