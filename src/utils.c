#include "utils.h"

void itoa(unsigned int input, char output[], unsigned short size){

    unsigned char tmp[size];
    unsigned short mod = 10, i = size, x = 0;
    
    while(input > 0){
        tmp[--i] = (input % mod) + '0';
        input /= mod;
    }
    
    for(unsigned short i = 0; i < size ; i++) 
        if(tmp[i] != '\0') output[x++] = tmp[i];
    
    output[++x] = '\0';
}
