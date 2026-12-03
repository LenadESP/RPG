#include "text_bank.h"
#include "text.h"
#include "text_table.h"

#include "raylib.h"
#include <stdlib.h>
#include <string.h>

struct TextEntry {
    const char *key;

    //Empty when the csv has no text for that language
    const char *texts[LANG_COUNT];

    //One flag per language, so each missing translation is logged once
    bool warned[LANG_COUNT];
};

//Every text points into the content of the file, so a text has no length limit
static int count_lines(const char *content){
    int lines = 1;

    for (const char *c = content; *c != '\0'; c++) {
        if (*c == '\n') {
            lines++;
        }
    }

    return lines;
}

static void add_entry(TextBank *bank, char *cells[], int count){
    TextEntry *entry = &bank->entries[bank->entry_count];

    entry->key = cells[0];

    for(int lang = 0; lang < LANG_COUNT; lang++){
        entry->texts[lang] = (lang + 1 < count) ? cells[lang + 1] : "";
    }

    bank->entry_count++;
}

bool text_bank_load(TextBank *bank, const char *path){
    bank->content = LoadFileText(path);
    bank->entries = NULL;
    bank->entry_count = 0;

    if(bank->content == NULL){
        TraceLog(LOG_WARNING, "Text file %s could not be read", path);
        return false;
    }

    bank->entries = calloc(count_lines(bank->content), sizeof(TextEntry));

    char *position = bank->content;
    char *line = text_table_next_line(&position);

    while(line != NULL){
        char *cells[LANG_COUNT + 1];
        int count = text_table_read_row(line, cells, LANG_COUNT + 1);

        if(count > 0){
            if(count < LANG_COUNT + 1){
                TraceLog(LOG_WARNING, "Text %s in %s has %d cells, it should have %d", cells[0], path, count, LANG_COUNT + 1);
            }

            add_entry(bank, cells, count);
        }

        line = text_table_next_line(&position);
    }

    return true;
}

static const char *text_for_language(TextEntry *entry){
    Language language = text_get_language();

    return text_pick_translation(entry->key, entry->texts[LANG_ES], entry->texts[language], &entry->warned[language]);
}

const char *text_bank_get(TextBank *bank, const char *key){
    for (int i = 0; i < bank->entry_count; i++) {
        if (strcmp(bank->entries[i].key, key) == 0) {
            return text_for_language(&bank->entries[i]);
        }
    }

    TraceLog(LOG_WARNING, "Text key %s is not in the level's text file", key);
    return key;
}

void text_bank_unload(TextBank *bank){
    free(bank->entries);
    UnloadFileText(bank->content);

    bank->entries = NULL;
    bank->entry_count = 0;
    bank->content = NULL;
}
