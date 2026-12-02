#include "config.h"
#include "tfidf.h"

void display_menu       ();
void display_documents  (char   documents   [MAX_DOCS][MAX_DOC_BUFFER]);
void display_stats      (char   documents   [MAX_DOCS][MAX_DOC_BUFFER]);
void display_tfidf      (float  tokens      [MAX_DOCS][MAX_DOC_TOKENS][SCHEMA], char document[MAX_DOCS][MAX_DOC_BUFFER]);
