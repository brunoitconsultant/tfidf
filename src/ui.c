#include <stdio.h>
#include "ui.h"

#define MAX_PAGESIZE        40

#define T_ORANGE            "\033[48;5;172m"
#define T_DARK              "\033[38;5;51;48;5;234m"
#define T_END               "\033[0m"
#define T_CHAR_CR           "\xE2\x86\xB5"
#define T_UP                "\033[1A"
#define T_HORIZ_ABS         "\033[61G"
#define T_ERASE_LINE        "\033[K"
#define T_ERASE_LINE_ABOVE  "\033[1A\r\033[K"
#define T_DOWN              "\033[1B"

void write(u8 *doc){
    s16 c; u32 i = 0;
    while((c = getchar()) != EOF) if(i++ < (MAX_DOC_BUFFER - 1)) *doc++ = c;
    *doc++ = '\0';
    clearerr(stdin);
}

c8 menu(){
    printf(" %s+--------------------------------------------------------+%s" "\n", T_ORANGE,            T_END  );
    printf(" %s| Pick one of the following operations (v2):             |%s\n",    T_ORANGE,            T_END  );
    printf(" %s+--------------------------------------------------------+%s\n",    T_ORANGE,            T_END  );
    printf(" %s|  %c. Upload Doc 1                                       |%s\n",   T_ORANGE, M_DOC_1,   T_END  );
    printf(" %s|  %c. Upload Doc 2                                       |%s\n",   T_ORANGE, M_DOC_2,   T_END  );
    printf(" %s|  %c. Upload Doc 3                                       |%s\n",   T_ORANGE, M_DOC_3,   T_END  );
    printf(" %s|  ------------------------------------------------------|%s\n",    T_ORANGE,            T_END  );
    printf(" %s|  %c. Show Statistics                                    |%s\n",   T_ORANGE, M_STATS,   T_END  );
    printf(" %s|  %c. Show Documents                                     |%s\n",   T_ORANGE, M_DOCS,    T_END  );
    printf(" %s|  %c. Show TF / IDF                                      |%s\n",   T_ORANGE, M_TFIDF,   T_END  );
    printf(" %s|  ------------------------------------------------------|%s\n",    T_ORANGE,            T_END  );
    printf(" %s|  %c  Exit                                               |%s\n",   T_ORANGE, M_EXIT,    T_END  );
    printf(" %s+--------------------------------------------------------+%s\n\n",  T_ORANGE,            T_END  ); 
    c8 t, c;
    while((t = getchar()) != '\n') { c = t; printf("\033[1A\r\033[K"); }
    return c;
}

void show_docs(const u8 (*docs)[MAX_DOC_BUFFER]){
    u8 id; u32 pos, page = 1; c8 t;
    printf(" %s+-------------+----------------+------+------------------+%s\n", T_DARK, T_END);
    printf(" %s| array       | address        | char | value            |%s\n", T_DARK, T_END);
    printf(" %s+-------------+----------------+------+------------------+%s\n", T_DARK, T_END);  
    for(id = 0; id < MAX_DOCS; id++){
        for(pos = 0; pos < (page * MAX_PAGESIZE) && *(*(docs + id) + pos) != '\0'; pos++){
            printf(" %s| %11d | %-10p | %-4d | %-16s |%s"
                , T_DARK
                , pos
                , (void*)&*(*(docs + id) + pos)
                , *(*(docs + id) + pos)
                , (*(*(docs + id) + pos) == '\n' ? T_CHAR_CR "               " : (c8[]){ *(*(docs + id) + pos), '\0' })
                , T_END
            );
            if(pos == (page * MAX_PAGESIZE) - 1){
                printf(" '+' for more ");
                while((t = getchar()) != '\n')
                    if(t == '+'){ page++; printf("\r%s%s%s%s\r", T_UP, T_HORIZ_ABS, T_ERASE_LINE, T_DOWN);} else break;
            }else printf("\n");
        }
    }
    printf(" %s+-------------+----------------+------+------------------+%s\n\n", T_DARK, T_END);
}

void show_stats(const u8 (*docs)[MAX_DOC_BUFFER]){
    u32 rows = 0, words = 0, chars = 0, c;
    u16 id; u8 cnt = 0; c8 chr, prev = '\0';
    printf(" %s+--------------------------------------------------------+%s\n", T_DARK, T_END);
    printf(" %s| Stats                                                  |%s\n", T_DARK, T_END);
    printf(" %s+--------------------------------------------------------+%s\n", T_DARK, T_END);
    for(id = 0; id < MAX_DOCS; id++){
        if((*(docs + id))[0] != '\0') cnt++;
        for(c = 0; (chr = *(*(docs + id) + c)) != '\0'; c++){
            if(chr == '\n') rows++; else chars++;
            if(
                ((chr >= 'A' && chr <= 'Z') || (chr >= 'a' && chr <= 'z') || (chr >= '0' && chr <= '9'))
                && (prev < '0' || (prev > '9' && prev < 'A') || ((prev > 'Z' && prev < 'a') && prev > 'z'))
            ) ++words;
            prev = chr;
        }
    }
    printf(" %s| Docs:  %-47d |%s\n %s| Chars: %-47d |%s\n %s| Rows:  %-47d |%s\n %s| Words: %-47d |%s\n", T_DARK, cnt, T_END, T_DARK, chars, T_END, T_DARK, rows, T_END, T_DARK, words, T_END);
    printf(" %s+--------------------------------------------------------+%s\n\n", T_DARK, T_END);
}

void show_tfidf(const f32 (*tokens)[MAX_DOC_TOKENS][SCHEMA], const u8 (*docs)[MAX_DOC_BUFFER]){
    u32 pos, page = 1; u16 doc, i; c8 t;
    printf(" %s+-----+------+----------------------+---------+----------+------------+-----------+--------------+------------+------------+%s\n", T_DARK, T_END);
    printf(" %s| Doc | Id   | Token                | Repeats | Doc Size | TF         | Corp Size | Seen in Docs | IDF        | TF/IDF     |%s\n", T_DARK, T_END);
    printf(" %s+-----+------+----------------------+---------+----------+------------+-----------+--------------+------------+------------+%s\n", T_DARK, T_END);
    for(doc = 0; doc < MAX_DOCS; doc++){
        for(pos = 0; pos < (page * MAX_PAGESIZE) && *(*(*(tokens + doc) + pos) + LENGTH) != '\0'; pos++){
            printf(" %s| %3d | %4.0f | ", T_DARK, doc, *(*(*(tokens + doc) + pos) + TOKEN));
            for(i = *(*(*(tokens + doc) + pos) + BYTE_OFFSET); i < *(*(*(tokens + doc) + pos) + BYTE_OFFSET) + *(*(*(tokens + doc) + pos) + LENGTH); i++){ printf("%c", *(*(docs + doc) + i)); }
            for(i = 0; i < (21 - *(*(*(tokens + doc) + pos) + LENGTH)); i++){ printf(" "); } printf("|%s", T_END);
            printf("%s %-7.0f | %-8.0f | %-10.8f | %-9.0f | %-12.0f | %-10.8f | %-10.8f |%s", 
                T_DARK
                , *(*(*(tokens + doc) + pos) + CNT)
                , *(*(*(tokens + doc) + pos) + DOC_TOKENS)
                , *(*(*(tokens + doc) + pos) + TF)
                , *(*(*(tokens + doc) + pos) + DOC_CNT)
                , *(*(*(tokens + doc) + pos) + DOC_FREQ)
                , *(*(*(tokens + doc) + pos) + IDF)
                , *(*(*(tokens + doc) + pos) + TFIDF)
                , T_END
            );
            if(pos == (page * MAX_PAGESIZE) - 1){
                printf(" press '+' & ENTER for more.. ");
                while((t = getchar()) != '\n')
                    if(t == '+'){ page++; printf("\r%s%s%s%s\r", T_UP, T_HORIZ_ABS, T_ERASE_LINE, T_DOWN);} else break;
            }else printf("\n");
        }
    }
    printf(" %s+-----+------+----------------------+---------+----------+------------+-----------+--------------+------------+------------+%s\n\n", T_DARK, T_END);
}
