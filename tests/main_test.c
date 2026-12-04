#include "wrap.h"
#include "canvas.h"
#include "settings.h"
#include "text.h"
#include "text_bank.h"

#include "raylib.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

//The game's main(), renamed by the Makefile
int game_main(void);

//Plaques and buttons, in canvas coordinates, from game.c
static const Rectangle config_plaque = {576.0f, 650.0f, 520.0f, 100.0f};
static const Rectangle play_plaque = {576.0f, 520.0f, 520.0f, 100.0f};
static const Rectangle exit_plaque = {576.0f, 780.0f, 520.0f, 100.0f};
static const Rectangle controls_tab = {188.0f, 510.0f, 304.0f, 64.0f};
static const Rectangle key_up_widget = {844.0f, 376.0f, 130.0f, 48.0f};
static const Rectangle apply_button = {208.0f, 786.0f, 388.0f, 70.0f};
static const Rectangle pause_to_menu_plaque = {576.0f, 550.0f, 520.0f, 100.0f};

//The file SOUND_UI_ACCEPT loads from, in sound.c
static const char *const accept_sound = "assets/Audio/Sounds/Menu/Accept3.wav";

//The sign's texts live in the level's csv
static const char *const camino_sur_csv = "assets/Text/act_1/camino_sur.csv";

//Frame when the "Pulsa E" prompt first showed next to the sign, or -1 if it never did
static int sign_frame = -1;

//Moves the mouse to the middle of an area, where it is on the real window, and clicks
static void click_area(Rectangle area){
    Rectangle screen = canvas_to_screen(area, canvas_get_transform());

    test_mouse.x = screen.x + screen.width / 2.0f;
    test_mouse.y = screen.y + screen.height / 2.0f;
    test_click_left = true;
}

//Walks up (the key rebound in phase 3) until the prompt shows, then talks to the sign.
//Every key goes through the settings, so a rebinding has to work for the walk to work
void scenario_step(int frame){
    //ENTER is the default key to skip loading (settings.c)
    if (frame == 5) {
        test_press_key = KEY_ENTER;
    }

    //Config -> Controls -> rebind "up" to I -> Apply -> ESC back to the menu
    if (frame == 20) {
        click_area(config_plaque);
    }

    if (frame == 25) {
        click_area(controls_tab);
    }

    if (frame == 30) {
        click_area(key_up_widget);
    }

    if (frame == 33) {
        test_type_key = KEY_I;
    }

    if (frame == 36) {
        click_area(apply_button);
    }

    if (frame == 45) {
        test_press_key = settings_get(SETTING_KEY_PAUSE_GAME);
    }

    if (frame == 50) {
        click_area(play_plaque);
    }

    //The player starts left of the sign, so first walk right to line up with it, then walk up
    //until the prompt is on screen. The prompt is drawn on the frame before, so look there
    if (frame >= 55 && frame < 75) {
        test_hold_key = settings_get(SETTING_KEY_RIGHT);
    }

    if (frame >= 75 && sign_frame < 0) {
        test_hold_key = settings_get(SETTING_KEY_UP);

        if (text_was_drawn(text_get(TXT_PRESS_INTERACT), frame - 1)) {
            sign_frame = frame;
            test_hold_key = 0;
        }
    }

    //The sign is read with the interact key: first line, then the second one
    if (sign_frame > 0 && frame == sign_frame + 2) {
        test_press_key = settings_get(SETTING_KEY_INTERACT);
    }

    if (sign_frame > 0 && frame == sign_frame + 70) {
        test_press_key = settings_get(SETTING_KEY_INTERACT);
    }

    //The second line types out slowly, so wait for it, then E closes the conversation
    if (sign_frame > 0 && frame == sign_frame + 230) {
        test_press_key = settings_get(SETTING_KEY_INTERACT);
    }

    //Back to the menu through the pause, then exit
    if (sign_frame > 0 && frame == sign_frame + 250) {
        test_press_key = settings_get(SETTING_KEY_PAUSE_GAME);
    }

    if (sign_frame > 0 && frame == sign_frame + 260) {
        click_area(pause_to_menu_plaque);
    }

    if (sign_frame > 0 && frame == sign_frame + 280) {
        click_area(exit_plaque);
    }

    //The walk gives up after five seconds without the prompt
    if (frame == 355 && sign_frame < 0) {
        test_hold_key = 0;
    }
}

//True when a text starting with this prefix was drawn on one of the frames from first to last
static bool text_was_drawn_between(const char *prefix, int first, int last){
    for (int frame = first; frame <= last; frame++) {
        if (text_was_drawn(prefix, frame)) {
            return true;
        }
    }

    return false;
}

//True when the file has exactly this line, newline included
static bool file_has_line(const char *path, const char *line){
    char buffer[256];
    FILE *file = fopen(path, "r");
    bool found = false;

    if (file == NULL) {
        return false;
    }

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (strcmp(buffer, line) == 0) {
            found = true;
        }
    }

    fclose(file);
    return found;
}

int main(void){
    int failures = 0;
    TextBank camino_sur_texts = {0};

    game_main();

    if (test_timed_out) {
        printf("FAIL: the game was still running after %d frames\n", test_max_frames);
        failures++;
    }

    //Config was clicked on frame 20, and that click plays the accept sound
    if (!sound_was_played(accept_sound, 20)) {
        printf("FAIL: the accept sound did not play when Config was clicked\n");
        failures++;
    }

    //The rebound key is in the game, and in the settings.conf of this run (raylib's KEY_I is 73)
    if (settings_get(SETTING_KEY_UP) != KEY_I) {
        printf("FAIL: key up is %d, expected %d (KEY_I)\n", settings_get(SETTING_KEY_UP), KEY_I);
        failures++;
    }

    if (!file_has_line("settings.conf", "key_up: 73\n")) {
        printf("FAIL: settings.conf does not have key_up: 73\n");
        failures++;
    }

    //Near the sign, the game shows the interact prompt
    if (sign_frame < 0) {
        printf("FAIL: the interact prompt never showed up next to the sign\n");
        failures++;
    } else {
        text_bank_load(&camino_sur_texts, camino_sur_csv);

        //The first line ends with "..." because more lines come after it
        char line_one[256];
        snprintf(line_one, sizeof(line_one), "%s...", text_bank_get(&camino_sur_texts, "CAMINO_SUR_SIGN_1"));
        const char *line_two = text_bank_get(&camino_sur_texts, "CAMINO_SUR_SIGN_2");

        if (!text_was_drawn_between(line_one, sign_frame + 2, sign_frame + 69)) {
            printf("FAIL: the sign's first line was not drawn: %s\n", line_one);
            failures++;
        }

        if (!text_was_drawn_between(line_two, sign_frame + 70, sign_frame + 229)) {
            printf("FAIL: the sign's second line was not drawn: %s\n", line_two);
            failures++;
        }

        text_bank_unload(&camino_sur_texts);
    }

    if (failures > 0) {
        return 1;
    }

    printf("PASS: rebound key walked to the sign, both lines drawn, game closed on frame %d\n", test_frame);
    return 0;
}
