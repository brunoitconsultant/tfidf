#ifndef UTILS_H
#define UTILS_H

/*      Signed                                                                                                                                                   */
typedef char           c8;          /* 1 byte:      -128                                                  > 127                                                  */
typedef float          f32;         /* 4 bytes:     -340,282,300,000,000,000,000,000,000,000,000,000,000  > 340,282,300,000,000,000,000,000,000,000,000,000,000  */
typedef int            s32;         /* 4 bytes:     -2'147'483'648                                        > 2'147'483'647                                        */
/*      Unsigned                                                                                                                                                 */
typedef unsigned short u16;         /* 2 bytes:     0                                                     > 65'535                                               */
typedef unsigned int   u32;         /* 4 bytes:     0                                                     > 4'294'967'295                                        */
typedef unsigned char  u8;          /* 1 byte:      0                                                     > 255                                                  */

void            concat  (char input[], char output[], unsigned int length);
void            itoa    (unsigned int input, char output[]);
unsigned int    djb2    (char input[], unsigned int size);
#endif
