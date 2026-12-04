#include <stdio.h>
#include "ui.h"

#define MAX_PAGESIZE        40

#define T_CYAN              "\033[44m\033[37m"
#define T_DARK              "\033[38;5;51;48;5;234m"
#define T_END               "\033[0m"
#define T_CHAR_CR           "\xE2\x86\xB5"
#define T_UP                "\033[1A"
#define T_HORIZ_ABS         "\033[49G"
#define T_ERASE_LINE        "\033[K"
#define T_ERASE_LINE_ABOVE  "\033[1A\r\033[K"
#define T_DOWN              "\033[1B"

unsigned int pos, page = 1;

void read_document(char output[MAX_DOC_BUFFER]){
    char c;
    unsigned int i = 0;
    while((c = getchar()) != EOF) if((i + 1) < MAX_DOC_BUFFER) output[i++] = c;
    output[i] = '\0';
    clearerr(stdin);
}

char menu(){
    printf(" %s+--------------------------------------------------------+%s" "\n", T_CYAN,              T_END  );
    printf(" %s| Pick one of the following operations:                  |%s\n",    T_CYAN,              T_END  );
    printf(" %s+--------------------------------------------------------+%s\n",    T_CYAN,              T_END  );
    printf(" %s|  %c. Upload Doc 1                                       |%s\n",   T_CYAN, M_DOC_1,     T_END  );
    printf(" %s|  %c. Upload Doc 2                                       |%s\n",   T_CYAN, M_DOC_2,     T_END  );
    printf(" %s|  %c. Upload Doc 3                                       |%s\n",   T_CYAN, M_DOC_3,     T_END  );
    printf(" %s|  ------------------------------------------------------|%s\n",    T_CYAN,              T_END  );
    printf(" %s|  %c. Show Statistics                                    |%s\n",   T_CYAN, M_STATS,     T_END  );
    printf(" %s|  %c. Show Documents                                     |%s\n",   T_CYAN, M_DOCS,      T_END  );
    printf(" %s|  %c. Show TF / IDF                                      |%s\n",   T_CYAN, M_TFIDF,     T_END  );
    printf(" %s|  ------------------------------------------------------|%s\n",    T_CYAN,              T_END  );
    printf(" %s|  %c  Exit                                               |%s\n",   T_CYAN, M_EXIT,      T_END  );
    printf(" %s+--------------------------------------------------------+%s\n\n",  T_CYAN,              T_END  ); 
    char t, c;
    while((t = getchar()) != '\n') { c = t; printf("\033[1A\r\033[K"); }
    return c;
}

void show_documents(char documents[MAX_DOCS][MAX_DOC_BUFFER]){
    printf(" %s+-------------+----------------+------+------------------+%s\n", T_DARK, T_END);
    printf(" %s| array       | address        | char | value            |%s\n", T_DARK, T_END);
    printf(" %s+-------------+----------------+------+------------------+%s\n", T_DARK, T_END);  
    for(unsigned short id = 0; id < MAX_DOCS; id++){
        for(pos = 0; pos < (page * MAX_PAGESIZE) && documents[id][pos] != '\0'; pos++){
            printf(" %s| %10d | %-10p | %-4d | %-17s |%s"
                , T_DARK
                , pos
                , (void*)&documents[id][pos]
                , documents[id][pos]
                , (documents[id][pos] == '\n' ? T_CHAR_CR "                " : (char[]){ documents[id][pos], '\0' })
                , T_END
            );
            if(pos == (page * MAX_PAGESIZE) - 1){
                printf(" '+' for more");
                unsigned char t;
                while((t = getchar()) != '\n')
                    if(t == '+'){ page++; printf("\r%s%s%s%s\r", T_UP, T_HORIZ_ABS, T_ERASE_LINE, T_DOWN);} else break;
            }else printf("\n");
        }
    }
    printf(" %s+-------------+----------------+------+------------------+%s\n\n", T_DARK, T_END);
}

void show_stats(char documents[MAX_DOCS][MAX_DOC_BUFFER]){
    unsigned int docs = 0, rows = 0, words = 0, chars = 0;
    unsigned char chr, prev = '\0';
    printf(" %s+--------------------------------------------------------+%s\n", T_DARK, T_END);
    printf(" %s| Stats                                                  |%s\n", T_DARK, T_END);
    printf(" %s+--------------------------------------------------------+%s\n", T_DARK, T_END);
    for(unsigned short id = 0; id < MAX_DOCS; id++){
        if(documents[id][0] != '\0') docs++;
        for(unsigned int c = 0; (chr = documents[id][c]) != '\0'; c++){
            if(chr == '\n') rows++; else chars++;
            if(
                ((chr >= 'A' && chr <= 'Z') || (chr >= 'a' && chr <= 'z') || (chr >= '0' && chr <= '9'))
                && (prev < '0' || (prev > '9' && prev < 'A') || ((prev > 'Z' && prev < 'a') && prev > 'z'))
            ) ++words;
            prev = chr;
        }
    }
    printf(" %s| Docs:  %-47d |%s\n %s| Chars: %-47d |%s\n %s| Rows:  %-47d |%s\n %s| Words: %-47d |%s\n", T_DARK, docs, T_END, T_DARK, chars, T_END, T_DARK, rows, T_END, T_DARK, words, T_END);
    printf(" %s+--------------------------------------------------------+%s\n\n", T_DARK, T_END);
}

void show_tfidf(float token[MAX_DOCS][MAX_DOC_TOKENS][SCHEMA], char document[MAX_DOCS][MAX_DOC_BUFFER]){
    printf(" %s+-----+------+----------------------+---------+----------+------------+-----------+--------------+------------+------------+%s\n", T_DARK, T_END);
    printf(" %s| Doc | Id   | Token                | Repeats | Doc Size | TF         | Corp Size | Seen in Docs | IDF        | TF/IDF     |%s\n", T_DARK, T_END);
    printf(" %s+-----+------+----------------------+---------+----------+------------+-----------+--------------+------------+------------+%s\n", T_DARK, T_END);
    for(unsigned short doc = 0; doc < MAX_DOCS; doc++){
        for(pos = 0; pos < (page * MAX_PAGESIZE) && token[doc][pos][LENGTH] != '\0'; pos++){
            printf(" %s| %3d | %4.0f | ", T_DARK,doc, token[doc][pos][TOKEN]);
            for(unsigned short i = token[doc][pos][BYTE_OFFSET]; i < (token[doc][pos][BYTE_OFFSET] + token[doc][pos][LENGTH]); i++){ printf("%c", document[doc][i]); }
            for(unsigned short i = 0; i < (21 - token[doc][pos][LENGTH]); i++){ printf(" "); } printf("|%s", T_END);
            printf("%s %-7.0f | %-8.0f | %-10.8f | %-9.0f | %-12.0f | %-10.8f | %-10.8f |%s", T_DARK, token[doc][pos][CNT], token[doc][pos][DOC_TOKENS], token[doc][pos][TF], token[doc][pos][DOC_CNT], token[doc][pos][DOC_FREQ], token[doc][pos][IDF], token[doc][pos][TFIDF], T_END);
            if(pos == (page * MAX_PAGESIZE) - 1){
                printf(" press '+' & ENTER for more.. ");
                unsigned char t;
                while((t = getchar()) != '\n')
                    if(t == '+'){ page++; printf("\r%s%s%s%s\r", T_UP, T_HORIZ_ABS, T_ERASE_LINE, T_DOWN);} else break;
            }else printf("\n");
        }
    }
    printf(" %s+-----+------+----------------------+---------+----------+------------+-----------+--------------+------------+------------+%s\n\n", T_DARK, T_END);
}

