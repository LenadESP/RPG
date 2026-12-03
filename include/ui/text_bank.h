#ifndef TEXT_BANK_H
#define TEXT_BANK_H

#include <stdbool.h>

//The texts of one level, read from its csv (key;es;en;eu)
typedef struct TextEntry TextEntry;

typedef struct TextBank {
    char *content;
    TextEntry *entries;
    int entry_count;
} TextBank;

bool text_bank_load(TextBank *bank, const char *path);
const char *text_bank_get(TextBank *bank, const char *key);
void text_bank_unload(TextBank *bank);

#endif
