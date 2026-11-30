#include <limits.h>
#include "utils.h"

#define CONCAT_SIZE     USHRT_MAX   //65.535 
#define ITOA_SIZE       10

void concat(unsigned char new[], unsigned char append2[]){
    unsigned char tmp[CONCAT_SIZE] = { '\0' };
    unsigned short p = 0;
    for(unsigned short i = 0; i < CONCAT_SIZE && append2[i] != '\0'; i++)   tmp[p++] = append2[i];
    for(unsigned short i = 0; i < CONCAT_SIZE && new[i] != '\0'; i++)       tmp[p++] = new[i];
    p = 0;
    for(unsigned short i = 0; i < CONCAT_SIZE && tmp[i] != '\0'; i++)       append2[p++] = tmp[i];
    append2[p] = '\0';
}

void itoa(unsigned int input, unsigned char output[]){

    unsigned short mod = ITOA_SIZE, i = ITOA_SIZE, x = 0;
    unsigned char tmp[ITOA_SIZE] = { '\0' };
   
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

unsigned int djb2(unsigned char input[]){
    unsigned int hash = 5381;
    for(unsigned int i = 0; i < UINT_MAX && input[i] != '\0'; i++) hash = ((hash << 5) + hash) + input[i];
    return hash;
}
