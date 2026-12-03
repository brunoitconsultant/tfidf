#include "utils.h"

#define ITOA_SIZE       10

void concat(char new[], char append2[], unsigned int length){
    char tmp[length];
    unsigned short p = 0;
    for(unsigned short i = 0; i < length && append2[i] != '\0'; i++)    tmp[p++] = append2[i];
    for(unsigned short i = 0; i < length && new[i] != '\0'; i++)        tmp[p++] = new[i];
    tmp[p] = '\0'; p = 0;
    for(unsigned short i = 0; i < length && tmp[i] != '\0'; i++)        append2[p++] = tmp[i];
    append2[p] = '\0';
}

void itoa(unsigned int input, char output[]){

    unsigned short mod = ITOA_SIZE, i = ITOA_SIZE, x = 0;
    char tmp[ITOA_SIZE] = { '\0' };
   
    if(input > 0){ 
        while(input > 0){
            tmp[--i] = (input % mod) + '0';
            input /= mod;
        }
    }else tmp[--i] = 0 + '0';
    
    for(unsigned short i = 0; i < ITOA_SIZE ; i++) 
        if(tmp[i] != '\0') output[x++] = tmp[i];
    
    output[++x] = '\0';
}

unsigned int djb2(char input[], unsigned int size){
    unsigned int hash = 5381;
    for(unsigned int i = 0; i < size && input[i] != '\0'; i++) hash = ((hash << 5) + hash) + input[i];
    return hash;
}
