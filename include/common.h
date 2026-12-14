#ifndef UTILS_H
#define UTILS_H

#define MAX_SIZE        65000

/*      Signed                                                                                                                                                      */
typedef char            c8;          /* 1 byte:      -128                                                  > 127                                                    */
typedef float           f32;         /* 4 bytes:     -340,282,300,000,000,000,000,000,000,000,000,000,000  > 340,282,300,000,000,000,000,000,000,000,000,000,000    */
typedef short           s16;         /* 2 bytes:     -32,768                                               > 32,767                                                 */
typedef int             s32;         /* 4 bytes:     -2'147'483'648                                        > 2'147'483'647                                          */

/*      Unsigned                                                                                                                                                    */
typedef unsigned char   u8;          /* 1 byte:      0                                                     > 255                                                    */
typedef unsigned short  u16;         /* 2 bytes:     0                                                     > 65'535                                                 */
typedef unsigned int    u32;         /* 4 bytes:     0                                                     > 4'294'967'295                                          */

void            concat  (const u8   *in, u8 *out    );
void            itoa    (u32        in,  u8 *out    );
u32             djb2    (const  u8  *in             );
#endif
