#ifndef TEST_WRAP_H
#define TEST_WRAP_H

#include "raylib.h"

#include <stdbool.h>

//Frames drawn so far. The tester's clock is this, times 1/60 s
extern int test_frame;

//The test gives up after this many frames
extern int test_max_frames;

//Set when the game is still running at test_max_frames
extern bool test_timed_out;

//What the keyboard and mouse do on this frame. Cleared before every frame
extern int test_press_key;
extern bool test_click_left;
extern Vector2 test_mouse;

//A key typed by the test. GetKeyPressed hands it out once, then it is cleared
extern int test_type_key;

//Called before every frame. Sets the keys and mouse above for that frame
void scenario_step(int frame);

//A key the test holds down. IsKeyDown answers yes for it on every frame
extern int test_hold_key;

//Every text the game drew, with the frame. Texts are cut to TEST_TEXT_LENGTH
#define TEST_TEXT_LENGTH 256
typedef struct DrawnText {
    int frame;
    char text[TEST_TEXT_LENGTH];
} DrawnText;

extern DrawnText test_texts_drawn[];
extern int test_texts_drawn_count;

//True when the game drew a text starting with this prefix on that frame
bool text_was_drawn(const char *prefix, int frame);

//Every PlaySound the game made, with the frame and the file it came from
typedef struct SoundPlayed {
    int frame;
    const char *path;
} SoundPlayed;

extern SoundPlayed test_sounds_played[];
extern int test_sounds_played_count;

//True when the game played the sound at this path on that frame
bool sound_was_played(const char *path, int frame);

#endif
