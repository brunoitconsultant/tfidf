#include "config.h"
#include "term.h"

void display_menu       ();
void display_library    (char library[][MAX_CHARS]);
void display_stats      (char library[][MAX_CHARS]);
void display_tfidf      (float term[][MAX_TERMS][TERM_ATT], char document[][MAX_CHARS]);
