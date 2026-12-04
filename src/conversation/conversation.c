#include "conversation.h"
#include "canvas.h"
#include "text.h"
#include "sound.h"

#include "raylib.h"

#include <string.h>

//The box at the bottom of the canvas, and the text inside it
static const Rectangle conversation_box = {160.0f, 670.0f, 1352.0f, 220.0f};
static const Rectangle conversation_text_area = {200.0f, 700.0f, 1272.0f, 160.0f};

//Border of DialogueBoxSimple.png, measured in its own pixels (6 of frame, the corners curve until 8)
static const int dialogue_box_border_px = 8;

//The last 4 bytes of shown_text stay free for the "..." and its '\0'
static const int shown_text_letter_limit = CONVERSATION_TEXT_MAX - 4;

//Letters per second for each text speed, in the same order as TextSpeed
static const float reveal_speeds[] = {
    [TEXT_SPEED_SLOW] = REVEAL_LETTERS_PER_SECOND_SLOW,
    [TEXT_SPEED_NORMAL] = REVEAL_LETTERS_PER_SECOND_NORMAL,
    [TEXT_SPEED_FAST] = REVEAL_LETTERS_PER_SECOND_FAST,
};

//Seconds a complete line waits before autoread moves on, in the same order as TextSpeed
static const float autoread_waits[] = {
    [TEXT_SPEED_SLOW] = AUTOREAD_WAIT_SECONDS_SLOW,
    [TEXT_SPEED_NORMAL] = AUTOREAD_WAIT_SECONDS_NORMAL,
    [TEXT_SPEED_FAST] = AUTOREAD_WAIT_SECONDS_FAST,
};

//Small button in the top right corner of the box, straddling its top edge
static const Rectangle autoread_button_area = {1368.0f, 648.0f, 120.0f, 44.0f};

//The name of who speaks, in the top left corner, straddling the top edge like the button
static const Rectangle speaker_area = {184.0f, 648.0f, 240.0f, 44.0f};

static bool has_next_line(const Conversation *conversation){
    return conversation->line + 1 < conversation->def->line_count;
}

//The "..." only shows once the line is complete, and only when the conversation goes on
static void build_shown_text(Conversation *conversation){
    memcpy(conversation->shown_text, conversation->current_text, conversation->shown_bytes);
    conversation->shown_text[conversation->shown_bytes] = '\0';

    if (conversation->line_complete && has_next_line(conversation)) {
        strcat(conversation->shown_text, "...");
    }
}

static void complete_line(Conversation *conversation){
    conversation->line_complete = true;
    conversation->wait_seconds = 0.0f;
    build_shown_text(conversation);
}

//Shows one more whole letter, so accents never get cut in half. Completes the line when nothing else fits
static void reveal_next_letter(Conversation *conversation){
    const char *next_letter = conversation->current_text + conversation->shown_bytes;
    int letter_bytes = 0;

    if (*next_letter == '\0') {
        complete_line(conversation);
        return;
    }

    GetCodepointNext(next_letter, &letter_bytes);

    if (conversation->shown_bytes + letter_bytes > shown_text_letter_limit) {
        complete_line(conversation);
        return;
    }

    conversation->shown_bytes += letter_bytes;
    build_shown_text(conversation);
}

static void show_whole_line(Conversation *conversation){
    while (!conversation->line_complete) {
        reveal_next_letter(conversation);
    }
}

static void show_line(Conversation *conversation){
    conversation->current_text = text_bank_get(conversation->bank, conversation->def->keys[conversation->line]);
    conversation->shown_bytes = 0;
    conversation->letters_to_reveal = 0.0f;
    conversation->letters_since_sound = 0;
    conversation->wait_seconds = 0.0f;
    conversation->line_complete = false;
    build_shown_text(conversation);

    if (conversation->current_text[0] == '\0') {
        complete_line(conversation);
    }
}

void conversation_start(Conversation *conversation, const ConversationDef *def, TextBank *bank){
    conversation->def = def;
    conversation->bank = bank;
    conversation->line = 0;
    conversation->active = (def->line_count > 0);

    if(conversation->active){
        play_sound(SOUND_DIALOGUE_OPEN, DIALOGUE_SOUND_VOLUME);
        show_line(conversation);
    }
}

static void conversation_advance(Conversation *conversation){
    if(!conversation->active){
        return;
    }

    conversation->line++;

    if(conversation->line >= conversation->def->line_count){
        conversation->active = false;
        return;
    }

    play_sound(SOUND_DIALOGUE_NEXT, DIALOGUE_SOUND_VOLUME);
    show_line(conversation);
}

void conversation_update(Conversation *conversation, float delta_seconds, TextSpeed speed, bool autoread){
    if (!conversation->active) {
        return;
    }

    if (!conversation->line_complete) {
        conversation->letters_to_reveal += delta_seconds * reveal_speeds[speed];

        while (!conversation->line_complete && conversation->letters_to_reveal >= 1.0f) {
            conversation->letters_to_reveal -= 1.0f;
            reveal_next_letter(conversation);
            conversation->letters_since_sound++;

            //The typing sound, once every few letters so it does not turn into a buzz
            if (conversation->letters_since_sound >= DIALOGUE_LETTERS_PER_SOUND) {
                conversation->letters_since_sound = 0;
                play_sound(SOUND_DIALOGUE_TEXT, DIALOGUE_TEXT_SOUND_VOLUME);
            }
        }

    } else if (autoread && has_next_line(conversation)) {
        conversation->wait_seconds += delta_seconds;

        if (conversation->wait_seconds >= autoread_waits[speed]) {
            conversation_advance(conversation);
        }
    }
}

//E while the letters are still coming shows the whole line. E once it is complete moves on
void conversation_interact(Conversation *conversation){
    if (conversation->line_complete) {
        conversation_advance(conversation);
    } else {
        show_whole_line(conversation);
    }
}

//Left click on the autoread button flips the setting. Other clicks are left to the rest of the game
void conversation_click(const Conversation *conversation, CanvasTransform transform){
    if (!conversation->active || !IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return;
    }

    if (CheckCollisionPointRec(canvas_mouse(transform), autoread_button_area)) {
        settings_toggle_autoread();
    }
}

bool conversation_active(const Conversation *conversation){
    return conversation->active;
}

void conversation_end(Conversation *conversation){
    conversation->active = false;
}

//Nothing is drawn when the line has no speaker or its name is empty
static void draw_speaker(const Conversation *conversation, CanvasTransform transform){
    if (conversation->def->speakers == NULL) {
        return;
    }

    const char *speaker_key = conversation->def->speakers[conversation->line];

    if (speaker_key == NULL) {
        return;
    }

    const char *speaker = text_bank_get(conversation->bank, speaker_key);

    if (speaker[0] == '\0') {
        return;
    }

    canvas_draw_texture(TEX_MAINMENU_NBUTTON, speaker_area, transform);
    text_draw(speaker, TEXT_TOGGLE, speaker_area, transform);
}

void conversation_draw(const Conversation *conversation, CanvasTransform transform){
    if(!conversation->active){
        return;
    }

    Texture2D frame = texture_get(TEX_UI_DIALOGUE_BOX).texture;
    NPatchInfo frame_info = {
        {0.0f, 0.0f, (float)frame.width, (float)frame.height},
        dialogue_box_border_px, dialogue_box_border_px, dialogue_box_border_px, dialogue_box_border_px, NPATCH_NINE_PATCH
    };

    DrawTextureNPatch(frame, frame_info, canvas_to_screen(conversation_box, transform), (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
    text_draw(conversation->shown_text, TEXT_DIALOGUE, conversation_text_area, transform);

    draw_speaker(conversation, transform);

    //With autoread on, the button stays in its hover look even without the mouse on it
    TextureId autoread_texture = TEX_MAINMENU_NBUTTON;
    TextStyle autoread_style = TEXT_TOGGLE_OFF;

    if (settings_get(SETTING_AUTOREAD)) {
        autoread_texture = TEX_MAINMENU_HBUTTON;
        autoread_style = TEXT_TOGGLE;
    }

    CanvasElement autoread_button = {autoread_texture, autoread_button_area, true, TEX_MAINMENU_HBUTTON};
    canvas_draw_elements(&autoread_button, 1, canvas_mouse(transform), transform);

    text_draw(text_get(TXT_AUTOREAD_BUTTON), autoread_style, autoread_button_area, transform);
}
