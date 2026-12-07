#include "common.h"

void concat(c8 input[], c8 output[], u32 length){
    c8 tmp[length];
    u16 p = 0;
    for(u16 i = 0; i < length && output[i] != '\0'; i++)     tmp[p++] = output[i];
    for(u16 i = 0; i < length && input[i] != '\0'; i++)      tmp[p++] = input[i];
    tmp[p] = '\0'; p = 0;
    for(u16 i = 0; i < length && tmp[i] != '\0'; i++)        output[p++] = tmp[i];
    output[p] = '\0';
}

void itoa(u32 input, c8 output[]){
    u16 mod = 10, i = 10, x = 0;
    c8 tmp[10] = { '\0' };
   
    if(input > 0){ 
        while(input > 0){
            tmp[--i] = (input % mod) + '0';
            input /= mod;
        }
    }else tmp[--i] = 0 + '0';
    for(u16 i = 0; i < 10 ; i++) if(tmp[i] != '\0') output[x++] = tmp[i];
    output[++x] = '\0';
}

u32 djb2(c8 input[], u32 length){   //aiming to refactro this now
    u32 hash = 5381;
    for(u32 i = 0; i < length && input[i] != '\0'; i++) hash = ((hash << 5) + hash) + input[i];
    return hash;
}
