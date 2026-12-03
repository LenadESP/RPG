#ifndef CONVERSATION_H
#define CONVERSATION_H

#include "text_bank.h"
#include "transform.h"

#include <stdbool.h>

//What a conversation says: one text key per line, in order
typedef struct ConversationDef {
    const char *const *keys;
    int line_count;
} ConversationDef;

typedef struct Conversation {
    const ConversationDef *def;
    TextBank *bank;
    int line;
    const char *current_text;
    bool active;
} Conversation;

void conversation_start(Conversation *conversation, const ConversationDef *def, TextBank *bank);
void conversation_advance(Conversation *conversation);
bool conversation_active(const Conversation *conversation);
void conversation_end(Conversation *conversation);
void conversation_draw(const Conversation *conversation, CanvasTransform transform);

#endif
