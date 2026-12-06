#include <math.h>
#include "tfidf.h"

c8              document        [MAX_DOCS][MAX_DOC_BUFFER]          = { { '\0' }        };
f32             token           [MAX_DOCS][MAX_DOC_TOKENS][SCHEMA]  = { { { '\0' } }    };
static          u32 doc_terms   [MAX_DOC_TOKENS][2] = { { '\0' } };
static          u32 term_cnt    [MAX_DOC_TOKENS][2] = { { '\0' } };
static void     tf              (c8 data[MAX_DOC_BUFFER],           u16 docid           );
static void     idf             (f32 token[MAX_DOCS][MAX_DOC_TOKENS][SCHEMA]            );
static void     clear           (                                                       );
static u32      doc_freq        (f32 hash                                               );
static u8       doc_cnt         (                                                       );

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
    clear();
    for(u16 doc = 0; doc < MAX_DOCS; doc++){    
        for(u32 t = 0; token[doc][t][LENGTH] != '\0'; t++){
            c8 tkey  [50]    = { '\0' }; 
            c8 thash [50]    = { '\0' };
            itoa(token[doc][t][DOC], tkey);
            concat((c8[]){ '_', '\0' }, tkey, 65000);
            itoa(token[doc][t][HASH], thash);
            concat(thash, tkey, 65000);
            u32 hash = djb2(tkey, 65000); 
            
            u16 id = (hash % MAX_DOC_TOKENS);
            while(doc_terms[id][0] > 0 && doc_terms[id][1] != token[doc][t][HASH]){ id++; }

            doc_terms[id][0] = hash;
            doc_terms[id][1] = token[doc][t][HASH];
        }
    }

    for(u32 i = 0; i < MAX_DOC_TOKENS; i++){
        if(doc_terms[i][0] != '\0'){
            u16 id = (doc_terms[i][1] % MAX_DOC_TOKENS);
            while(term_cnt[id][0] > 0 && term_cnt[id][0] != doc_terms[i][1]){ id++; }
            term_cnt[id][0] = doc_terms[i][1];
            term_cnt[id][1]++;
        }
    }
   
    for(u16 doc = 0; doc < MAX_DOCS; doc++){
        for(u32 t = 0; token[doc][t][LENGTH] != '\0'; t++){
            token[doc][t][DOC_FREQ] = doc_freq(token[doc][t][HASH]);
            token[doc][t][DOC_CNT]  = doc_cnt(); 
            token[doc][t][IDF]      = log(token[doc][t][DOC_CNT] / token[doc][t][DOC_FREQ]);
            token[doc][t][TFIDF]    = token[doc][t][TF] * token[doc][t][IDF];
        }
    }
}

static void clear(){
    for(u32 i = 0; i < MAX_DOC_TOKENS; i++) { doc_terms[i][0] = '\0'; doc_terms[i][1] = '\0'; }
    for(u32 i = 0; i < MAX_DOC_TOKENS; i++) { term_cnt[i][0] = '\0'; term_cnt[i][1] = '\0'; }
}

static u32 doc_freq(f32 hash){ u32 ret = 0; for(u32 i = 0; i < MAX_DOC_TOKENS; i++) if(term_cnt[i][0] == hash) { ret = term_cnt[i][1]; } return ret; }

static u8 doc_cnt(){
    u8 cnt = 0;
    for(u8 i = 0; i < MAX_DOCS; i++) if(document[i][0] != '\0') cnt++;
    return cnt;
}
