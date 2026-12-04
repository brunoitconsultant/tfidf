#include "utils.h"

void concat(char input[], char output[], unsigned int length){
    char tmp[length];
    unsigned short p = 0;
    for(unsigned short i = 0; i < length && output[i] != '\0'; i++)     tmp[p++] = output[i];
    for(unsigned short i = 0; i < length && input[i] != '\0'; i++)      tmp[p++] = input[i];
    tmp[p] = '\0'; p = 0;
    for(unsigned short i = 0; i < length && tmp[i] != '\0'; i++)        output[p++] = tmp[i];
    output[p] = '\0';
}

void itoa(unsigned int input, char output[]){
    unsigned short mod = 10, i = 10, x = 0;
    char tmp[10] = { '\0' };
   
    if(input > 0){ 
        while(input > 0){
            tmp[--i] = (input % mod) + '0';
            input /= mod;
        }
    }else tmp[--i] = 0 + '0';
    for(unsigned short i = 0; i < 10 ; i++) if(tmp[i] != '\0') output[x++] = tmp[i];
    output[++x] = '\0';
}

unsigned int djb2(char input[], unsigned int length){
    unsigned int hash = 5381;
    for(unsigned int i = 0; i < length && input[i] != '\0'; i++) hash = ((hash << 5) + hash) + input[i];
    return hash;
}
