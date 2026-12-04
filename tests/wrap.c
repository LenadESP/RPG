#include "wrap.h"
#include "raylib.h"

#include <stdbool.h>
#include <string.h>

//Every frame lasts this long on the tester's clock, however long it really took
#define SIM_FRAME_SECONDS (1.0 / 60.0)

//Eight seconds of game, at 60 frames per second
#define MAX_FRAMES (8 * 60)

#define MAX_SOUNDS_LOADED 16
#define MAX_SOUNDS_PLAYED 256
#define MAX_TEXTS_DRAWN 32768

int test_frame = 0;
int test_max_frames = MAX_FRAMES;
bool test_timed_out = false;

int test_press_key = 0;
bool test_click_left = false;
Vector2 test_mouse = {0.0f, 0.0f};
int test_type_key = 0;
int test_hold_key = 0;

DrawnText test_texts_drawn[MAX_TEXTS_DRAWN];
int test_texts_drawn_count = 0;

SoundPlayed test_sounds_played[MAX_SOUNDS_PLAYED];
int test_sounds_played_count = 0;

//Each sound has its own buffer, so the buffer tells the sounds apart
typedef struct LoadedSound {
    const char *path;
    const void *buffer;
} LoadedSound;

static LoadedSound loaded_sounds[MAX_SOUNDS_LOADED];
static int loaded_sounds_count = 0;

//--- clock: the game sees the same time on every run ---

double __wrap_GetTime(void){
    return test_frame * SIM_FRAME_SECONDS;
}

float __wrap_GetFrameTime(void){
    return (float)SIM_FRAME_SECONDS;
}

//--- frames: the game calls WindowShouldClose at the top of each loop, and EndDrawing at the bottom ---

bool __wrap_WindowShouldClose(void){
    test_press_key = 0;
    test_click_left = false;

    if (test_frame >= test_max_frames) {
        test_timed_out = true;
        return true;
    }

    scenario_step(test_frame);
    return false;
}

//The real raylib function, which --wrap leaves under this name
void __real_EndDrawing(void);

void __wrap_EndDrawing(void){
    __real_EndDrawing();
    test_frame++;
}

//--- input: only what the scenario asked for ---

bool __wrap_IsKeyPressed(int key){
    return test_press_key != 0 && key == test_press_key;
}

bool __wrap_IsKeyDown(int key){
    return test_hold_key != 0 && key == test_hold_key;
}

bool __wrap_IsMouseButtonPressed(int button){
    return test_click_left && button == MOUSE_BUTTON_LEFT;
}

bool __wrap_IsMouseButtonDown(int button){
    return false;
}

Vector2 __wrap_GetMousePosition(void){
    return test_mouse;
}

int __wrap_GetKeyPressed(void){
    int key = test_type_key;

    test_type_key = 0;
    return key;
}

//--- sound: remember which file each sound came from, and which ones are played ---

//The real raylib functions, which --wrap leaves under these names
Sound __real_LoadSound(const char *fileName);
void __real_PlaySound(Sound sound);

Sound __wrap_LoadSound(const char *fileName){
    Sound sound = __real_LoadSound(fileName);

    if (loaded_sounds_count < MAX_SOUNDS_LOADED) {
        loaded_sounds[loaded_sounds_count].path = fileName;
        loaded_sounds[loaded_sounds_count].buffer = sound.stream.buffer;
        loaded_sounds_count++;
    }

    return sound;
}

void __wrap_PlaySound(Sound sound){
    for (int i = 0; i < loaded_sounds_count; i++) {
        if (loaded_sounds[i].buffer == sound.stream.buffer && test_sounds_played_count < MAX_SOUNDS_PLAYED) {
            test_sounds_played[test_sounds_played_count].frame = test_frame;
            test_sounds_played[test_sounds_played_count].path = loaded_sounds[i].path;
            test_sounds_played_count++;
        }
    }

    __real_PlaySound(sound);
}

bool sound_was_played(const char *path, int frame){
    for (int i = 0; i < test_sounds_played_count; i++) {
        if (test_sounds_played[i].frame == frame && strcmp(test_sounds_played[i].path, path) == 0) {
            return true;
        }
    }

    return false;
}

//--- text: remember every text the game draws, once per frame ---

//The real raylib function, which --wrap leaves under this name
void __real_DrawTextEx(Font font, const char *text, Vector2 position, float fontSize, float spacing, Color tint);

void __wrap_DrawTextEx(Font font, const char *text, Vector2 position, float fontSize, float spacing, Color tint){
    //The game draws each text several times per frame (outline and shadow). Keep it once.
    //This frame's texts are at the end of the list, so only look back while the frame is the same
    bool already_logged = false;

    for (int i = test_texts_drawn_count - 1; i >= 0 && test_texts_drawn[i].frame == test_frame; i--) {
        if (strncmp(test_texts_drawn[i].text, text, TEST_TEXT_LENGTH - 1) == 0) {
            already_logged = true;
            break;
        }
    }

    if (!already_logged && test_texts_drawn_count < MAX_TEXTS_DRAWN) {
        DrawnText *drawn = &test_texts_drawn[test_texts_drawn_count];

        drawn->frame = test_frame;
        strncpy(drawn->text, text, TEST_TEXT_LENGTH - 1);
        drawn->text[TEST_TEXT_LENGTH - 1] = '\0';
        test_texts_drawn_count++;
    }

    __real_DrawTextEx(font, text, position, fontSize, spacing, tint);
}

bool text_was_drawn(const char *prefix, int frame){
    for (int i = 0; i < test_texts_drawn_count; i++) {
        if (test_texts_drawn[i].frame == frame && strncmp(test_texts_drawn[i].text, prefix, strlen(prefix)) == 0) {
            return true;
        }
    }

    return false;
}
