#ifndef UTILS_H
#define UTILS_H

void            concat  (char input[], char output[], unsigned int length);
void            itoa    (unsigned int input, char output[]);
unsigned int    djb2    (char input[], unsigned int size);
#endif
