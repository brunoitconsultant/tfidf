#include "common.h"

void concat(const u8 *in, u8 *out){
    u16 i, p = 0;
    for(i = 0; i < MAX_SIZE && *(out+ i) != '\0'; i++)  *(out + (p++)) = *(out + i);
    for(i = 0; i < MAX_SIZE && *(in + i) != '\0'; i++)  *(out + (p++)) = *(in  + i);
    *(out + p) = '\0';
}

void itoa(u32 in, u8 *out){
    u16 mod = 10, i = 10, x = 0;
    u8 tmp[10] = { '\0' }; 
    if(in > 0){ 
        while(in > 0){
            tmp[--i] = (in % mod) + '0';
            in /= mod;
        }
    }else tmp[--i] = 0 + '0';
    for(i = 0; i < 10 ; i++) if(*(tmp + i) != '\0') *(out + (x++)) = *(tmp + i);
    *(out + (++x)) = '\0';
}

u32 djb2(const u8 *in){
    u32 hash = 5381, i;
    for(i = 0; i < MAX_SIZE && *(in + i) != '\0'; i++) hash = ((hash << 5) + hash) + *(in + i);
    return hash;
}
