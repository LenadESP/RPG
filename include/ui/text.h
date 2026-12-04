#ifndef TEXT_H
#define TEXT_H

#include "raylib.h"
#include "transform.h"

#include <stdbool.h>

//If there's no translation, LANG_ES is the text
typedef enum {
    LANG_ES,
    LANG_EN,
    LANG_EU,
    LANG_COUNT
} Language;

typedef enum {
    TXT_PLAY,
    TXT_CONFIG,
    TXT_EXIT,
    TXT_RESUME,
    TXT_TO_MENU,

    //Settings menu
    TXT_GENERAL,
    TXT_VIDEO,
    TXT_AUDIO,
    TXT_CONTROLS,
    TXT_LANGUAGE,
    TXT_APPLY,
    TXT_CANCEL,
    TXT_RESET,
    TXT_YES,
    TXT_NO,
    TXT_TEXT_SPEED,
    TXT_SLOW,
    TXT_NORMAL,
    TXT_FAST,
    TXT_AUTOREAD,
    TXT_AUTOREAD_BUTTON,
    TXT_DISPLAY_MODE,
    TXT_WINDOWED,
    TXT_FULLSCREEN,
    TXT_BORDERLESS,
    TXT_BRIGHTNESS,
    TXT_MASTER_VOLUME,
    TXT_MUSIC,
    TXT_SOUND_EFFECTS,
    TXT_INTERFACE,
    TXT_AMBIENCE,
    TXT_DIALOGUE,
    TXT_MOVEMENT,
    TXT_UP,
    TXT_DOWN,
    TXT_LEFT,
    TXT_RIGHT,
    TXT_SKIP_LOADING,
    TXT_PAUSE_GAME,
    TXT_INTERACT,
    TXT_PRESS_A_KEY,
    TXT_PRESS_INTERACT,
    TXT_EUSKARA,
    TXT_CASTELLANO,
    TXT_ENGLISH,

    //Debug legend
    TXT_DEBUG_LEGEND_EXIT,
    TXT_DEBUG_LEGEND_INTERACT,
    TXT_DEBUG_LEGEND_HITBOX,
    TXT_DEBUG_LEGEND_COLLISION,

    TXT_COUNT
} TextId;

typedef enum {
    TEXT_BUTTON,
    TEXT_TOGGLE,
    TEXT_TOGGLE_OFF,
    TEXT_TAB,
    TEXT_HEADER,
    TEXT_LABEL,
    TEXT_VALUE,
    TEXT_MUTED,
    TEXT_CONFLICT,
    TEXT_DIALOGUE,
    TEXT_NAMETAG,
    TEXT_STYLE_COUNT
} TextStyle;

void font_load(void);
void font_unload(void);
void text_init(void);
void text_set_language(Language language);
Language text_get_language(void);
const char *text_get(TextId id);

//The translation, or the spanish text when there is none, or the key. Logs the missing one once per warned flag
const char *text_pick_translation(const char *key, const char *spanish, const char *translation, bool *warned);
void text_draw(const char *text, TextStyle style, Rectangle area, CanvasTransform transform);

#endif
