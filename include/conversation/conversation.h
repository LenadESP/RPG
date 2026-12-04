#ifndef CONVERSATION_H
#define CONVERSATION_H

#include "text_bank.h"
#include "transform.h"
#include "settings.h"
#include "defines.h"

#include <stdbool.h>

//Each line ends with "..." only while the conversation goes on, never on its last line.
//E shows the rest of a line that is still being typed, and moves on once it is complete.
//With autoread on, a complete line moves on by itself after a wait that follows the text speed, but the last line waits for E.
//The button in the corner of the box turns autoread on and off, and it is the same setting as in Settings.

//The clues of the act: talking to the thing that holds one marks it as found
typedef enum {
    CLUE_NONE,
    CLUE_BAKERY,
    CLUE_SCHOOL,
    CLUE_WELL
} ClueId;

//What a conversation says: one text key per line, in order.
//speakers has one text key per line too, for the name shown over the box. NULL (a sign) shows no name, and so does a NULL line in it (the narrator)
//clue is the clue this conversation finds, CLUE_NONE for none. ends_act is true for the last scene of the act
typedef struct ConversationDef {
    const char *const *keys;
    int line_count;
    const char *const *speakers;
    ClueId clue;
    bool ends_act;
} ConversationDef;

typedef struct Conversation {
    const ConversationDef *def;
    TextBank *bank;
    int line;
    const char *current_text;
    char shown_text[CONVERSATION_TEXT_MAX];
    int shown_bytes;
    float letters_to_reveal;
    int letters_since_sound;
    bool line_complete;
    float wait_seconds;
    bool active;
} Conversation;

void conversation_start(Conversation *conversation, const ConversationDef *def, TextBank *bank);
void conversation_update(Conversation *conversation, float delta_seconds, TextSpeed speed, bool autoread);
void conversation_interact(Conversation *conversation);
void conversation_click(const Conversation *conversation, CanvasTransform transform);
bool conversation_active(const Conversation *conversation);
void conversation_end(Conversation *conversation);
void conversation_draw(const Conversation *conversation, CanvasTransform transform);

#endif
