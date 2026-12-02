#include "config.h"
#include "token.h"

void display_menu       ();
void display_library    (char library[][MAX_CHARS]);
void display_stats      (char library[][MAX_CHARS]);
void display_tfidf      (float token[][MAX_TERMS][SCHEMA], char document[][MAX_CHARS]);
