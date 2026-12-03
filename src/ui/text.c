#include "text.h"
#include "text_table.h"
#include "canvas.h"
#include "defines.h"
#include "colors.h"

#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

//Alagard, with the accents added by tools/font/add_accents.py (the original has none)
static const char *font_path = "assets/Ui/Font/AlagardES.ttf";

//Raylib only loads the letters in this list. Anything else comes out as '?'
static const char *font_characters =
    " !\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~"
    "áéíóúüñÁÉÍÓÚÜÑ¿¡";

static const char *ui_text_path = "assets/Text/ui.csv";

//The name of each TextId, as it is written in ui.csv
static const char *text_keys[TXT_COUNT] = {
    [TXT_PLAY] = "TXT_PLAY",
    [TXT_CONFIG] = "TXT_CONFIG",
    [TXT_EXIT] = "TXT_EXIT",
    [TXT_RESUME] = "TXT_RESUME",
    [TXT_TO_MENU] = "TXT_TO_MENU",
    [TXT_GENERAL] = "TXT_GENERAL",
    [TXT_VIDEO] = "TXT_VIDEO",
    [TXT_AUDIO] = "TXT_AUDIO",
    [TXT_CONTROLS] = "TXT_CONTROLS",
    [TXT_LANGUAGE] = "TXT_LANGUAGE",
    [TXT_APPLY] = "TXT_APPLY",
    [TXT_CANCEL] = "TXT_CANCEL",
    [TXT_RESET] = "TXT_RESET",
    [TXT_SHOW_HINTS] = "TXT_SHOW_HINTS",
    [TXT_YES] = "TXT_YES",
    [TXT_NO] = "TXT_NO",
    [TXT_TEXT_SPEED] = "TXT_TEXT_SPEED",
    [TXT_SLOW] = "TXT_SLOW",
    [TXT_NORMAL] = "TXT_NORMAL",
    [TXT_FAST] = "TXT_FAST",
    [TXT_DISPLAY_MODE] = "TXT_DISPLAY_MODE",
    [TXT_WINDOWED] = "TXT_WINDOWED",
    [TXT_FULLSCREEN] = "TXT_FULLSCREEN",
    [TXT_BORDERLESS] = "TXT_BORDERLESS",
    [TXT_BRIGHTNESS] = "TXT_BRIGHTNESS",
    [TXT_MASTER_VOLUME] = "TXT_MASTER_VOLUME",
    [TXT_MUSIC] = "TXT_MUSIC",
    [TXT_SOUND_EFFECTS] = "TXT_SOUND_EFFECTS",
    [TXT_INTERFACE] = "TXT_INTERFACE",
    [TXT_AMBIENCE] = "TXT_AMBIENCE",
    [TXT_DIALOGUE] = "TXT_DIALOGUE",
    [TXT_MOVEMENT] = "TXT_MOVEMENT",
    [TXT_UP] = "TXT_UP",
    [TXT_DOWN] = "TXT_DOWN",
    [TXT_LEFT] = "TXT_LEFT",
    [TXT_RIGHT] = "TXT_RIGHT",
    [TXT_SKIP_LOADING] = "TXT_SKIP_LOADING",
    [TXT_PAUSE_GAME] = "TXT_PAUSE_GAME",
    [TXT_PRESS_A_KEY] = "TXT_PRESS_A_KEY",
    [TXT_EUSKARA] = "TXT_EUSKARA",
    [TXT_CASTELLANO] = "TXT_CASTELLANO",
    [TXT_ENGLISH] = "TXT_ENGLISH",
};

//Longest text the table can hold, the end of the string included
#define TEXT_MAX_LENGTH 256

static char text_strings[TXT_COUNT][LANG_COUNT][TEXT_MAX_LENGTH];

static bool missing_logged[TXT_COUNT][LANG_COUNT];

typedef struct {
    float font_size;
    bool centered;
    bool outline;
    Color color;
} TextStyleDef;

//Buttons get an outline, everything else a shadow. Not centered means left aligned
static const TextStyleDef text_style_defs[TEXT_STYLE_COUNT] = {
    [TEXT_BUTTON]   = {48.0f, true,  true,  COLOR_CREAM},
    [TEXT_TAB]      = {40.0f, true,  true,  COLOR_CREAM},
    [TEXT_HEADER]   = {40.0f, false, false, COLOR_CREAM},
    [TEXT_LABEL]    = {32.0f, false, false, COLOR_CREAM},
    [TEXT_VALUE]    = {32.0f, true,  false, COLOR_CREAM},
    [TEXT_MUTED]    = {32.0f, false, false, COLOR_FADED_BROWN},
    [TEXT_CONFLICT] = {32.0f, true,  false, COLOR_CLASH_RED},
};

//Used for both the outline and the shadow
static const Color dark_color = COLOR_DARK_PURPLE;

static Font font;
static Language current_language = LANG_EU;

void font_load(void){
    int character_count = 0;
    int *characters = LoadCodepoints(font_characters, &character_count);
    font = LoadFontEx(font_path, FONT_LOAD_SIZE, characters, character_count);
    UnloadCodepoints(characters);

    //If it fails raylib draws with its own font, so it's just a warning
    if(!IsFontValid(font)){
        TraceLog(LOG_WARNING, "ERROR! Asset %s could not load properly. Please check game integrity.", font_path);
    }

    //Loaded big and scaled down, like the menu textures
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
}

void font_unload(void){
    UnloadFont(font);
}

void text_set_language(Language language){
    current_language = language;
}

static TextId text_id_from_key(const char *key){
    for (int id = 0; id < TXT_COUNT; id++) {
        if (strcmp(text_keys[id], key) == 0) {
            return id;
        }
    }

    return TXT_COUNT;
}

//One line of ui.csv: key;es;en;eu. The header and the comments are skipped
static void load_text_line(char *line){
    char *cells[LANG_COUNT + 1];
    size_t length = strlen(line);

    if(length > 0 && line[length - 1] == '\r'){
        line[length - 1] = '\0';
    }

    //The byte order mark Excel adds at the start of the file
    if(strncmp(line, "\xEF\xBB\xBF", 3) == 0){
        line += 3;
    }

    if(line[0] == '#' || line[0] == '\0'){
        return;
    }

    int count = text_table_split(line, cells, LANG_COUNT + 1);

    if(strcmp(cells[0], "key") == 0){
        return;
    }

    TextId id = text_id_from_key(cells[0]);

    if(id == TXT_COUNT){
        TraceLog(LOG_WARNING, "Text key %s in %s is not a TextId", cells[0], ui_text_path);
        return;
    }

    //A column missing from the end of the line stays empty
    for(int lang = 0; lang < LANG_COUNT && lang + 1 < count; lang++){
        snprintf(text_strings[id][lang], TEXT_MAX_LENGTH, "%s", cells[lang + 1]);
        text_table_unescape(text_strings[id][lang]);
    }
}

void text_init(void){
    char *content = LoadFileText(ui_text_path);

    if(content == NULL){
        TraceLog(LOG_WARNING, "Text file %s could not be read. Every text will show its key instead.", ui_text_path);
        return;
    }

    char *line = content;

    while(line != NULL){
        char *line_end = strchr(line, '\n');

        if(line_end != NULL){
            *line_end = '\0';
        }

        load_text_line(line);

        line = (line_end != NULL) ? line_end + 1 : NULL;
    }

    UnloadFileText(content);
}

const char *text_get(TextId id){
    if(text_strings[id][current_language][0] != '\0'){
        return text_strings[id][current_language];
    }

    //No translation for this language: the spanish one
    if(text_strings[id][LANG_ES][0] != '\0'){
        return text_strings[id][LANG_ES];
    }

    if(!missing_logged[id][current_language]){
        missing_logged[id][current_language] = true;
        TraceLog(LOG_WARNING, "Text %s has no string in language %d, showing its key", text_keys[id], current_language);
    }

    return text_keys[id];
}

void text_draw(const char *text, TextStyle style, Rectangle area, CanvasTransform transform){
    TextStyleDef def = text_style_defs[style];
    float font_size = def.font_size * transform.scale;
    Vector2 text_size = MeasureTextEx(font, text, font_size, 0);
    Rectangle screen_area = canvas_to_screen(area, transform);

    //Always centered vertically
    Vector2 position = {screen_area.x, screen_area.y + (screen_area.height - text_size.y) / 2.0f};

    if(def.centered){
        position.x += (screen_area.width - text_size.x) / 2.0f;
    }

    if(def.outline){
        //Outline: the text 8 times around itself in the dark color, then the real one on top
        float outline_width = TEXT_OUTLINE_WIDTH * transform.scale;

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                //The middle one would be covered by the real text anyway
                if (dx == 0 && dy == 0) {
                    continue;
                }

                Vector2 outline_position = {position.x + dx * outline_width, position.y + dy * outline_width};
                DrawTextEx(font, text, outline_position, font_size, 0, dark_color);
            }
        }
    } else {
        float shadow_offset = TEXT_SHADOW_OFFSET * transform.scale;
        Vector2 shadow_position = {position.x + shadow_offset, position.y + shadow_offset};
        DrawTextEx(font, text, shadow_position, font_size, 0, dark_color);
    }

    DrawTextEx(font, text, position, font_size, 0, def.color);
}
