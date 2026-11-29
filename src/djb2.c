#include <limits.h>
#include "djb2.h"

unsigned int djb2(unsigned char input[]){
    unsigned int hash = 5381;
    for(unsigned int i = 0; i < UINT_MAX && input[i] != '\0'; i++) hash = ((hash << 5) + hash) + input[i];
    return hash;
}
