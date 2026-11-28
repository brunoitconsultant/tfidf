#include "utils.h"

void itoa(unsigned int input, char output[]){

    unsigned short mod = 10, i = SIZE, x = 0;
    unsigned char tmp[SIZE] = { '\0' };
    
    while(input > 0){
        tmp[--i] = (input % mod) + '0';
        input /= mod;
    }
    
    for(unsigned short i = 0; i < SIZE ; i++) 
        if(tmp[i] != '\0') output[x++] = tmp[i];
    
    output[++x] = '\0';
}

void concat(char input1[], char input2[], char output[]){ }
