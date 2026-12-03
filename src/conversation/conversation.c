#include "conversation.h"
#include "canvas.h"
#include "text.h"

#include "raylib.h"

//The box at the bottom of the canvas, and the text inside it
static const Rectangle conversation_box = {160.0f, 730.0f, 1352.0f, 160.0f};
static const Rectangle conversation_text_area = {200.0f, 730.0f, 1272.0f, 160.0f};

static void show_line(Conversation *conversation){
    conversation->current_text = text_bank_get(conversation->bank, conversation->def->keys[conversation->line]);
}

void conversation_start(Conversation *conversation, const ConversationDef *def, TextBank *bank){
    conversation->def = def;
    conversation->bank = bank;
    conversation->line = 0;
    conversation->active = (def->line_count > 0);

    if(conversation->active){
        show_line(conversation);
    }
}

void conversation_advance(Conversation *conversation){
    if(!conversation->active){
        return;
    }

    conversation->line++;

    if(conversation->line >= conversation->def->line_count){
        conversation->active = false;
        return;
    }

    show_line(conversation);
}

bool conversation_active(const Conversation *conversation){
    return conversation->active;
}

void conversation_end(Conversation *conversation){
    conversation->active = false;
}

void conversation_draw(const Conversation *conversation, CanvasTransform transform){
    if(!conversation->active){
        return;
    }

    DrawRectangleRec(canvas_to_screen(conversation_box, transform), Fade(BLACK, 0.8f));
    text_draw(conversation->current_text, TEXT_LABEL, conversation_text_area, transform);
}
