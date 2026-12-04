#include "input.h"
#include "entity.h"
#include "player.h"
#include "animation.h"
#include "game.h"
#include "raylib.h"
#include "camera.h"
#include "texture.h"
#include "level.h"
#include "conversation.h"
#include "sound.h"
#include "music.h"
#include "text.h"
#include "settings.h"
#include "canvas.h"
#include "debug.h"

#include "defines.h"

#include <stdlib.h>
#include <stdbool.h>

static void game_shutdown(void);

//state functions
static void start_game(void);
static void set_playing(void);
static void set_paused(void);
static void set_menu(void);
static void open_settings(void);
static void close_settings(void);
static void close_game(void);
static void set_conversation(void);

//NOTICE: close game and game shutdown are NOT the same. close game just sends the closing signal, and game shutdown handles the actual logic.

static double accumulator = 0.0;
static double last_time = 0.0;
static bool should_close_game = false;

//Counts the game ticks, shown by the debug overlay
static unsigned long long tick_count = 0;

typedef enum {
        GAME_MENU,      
        GAME_PLAYING,   
        GAME_PAUSED,
        GAME_LOADING,
        GAME_SETTINGS,
        GAME_CONVERSATION
} GameState;

//The game starts on the loading screen
static GameState game_state = GAME_LOADING;

//Settings opens from the menu or the pause, and closing goes back there
static GameState state_before_settings = GAME_MENU;

//The level being played: its map, its size in pixels and its music
static Level level = {0};

//The whole world: the player in slot 0, the level's npcs after it. Here so Play can start the act again
static Entity entities[MAX_ENTITIES] = {0};

int main(void) {
    PlayerInput player_input = {0};
    UIInput ui_input = {0};

    bool debug = false;

    entities[0] = player_init();
    Entity *player = &entities[0];

    const float tick_duration = 1.0 / TICK_RATE;

    Camera2D camera = {0};

    //Start window
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_MAXIMIZED);
    InitWindow(1280, 720, "El Último Habitante"); //16:9
    InitAudioDevice();
    SetExitKey(KEY_NULL);
    SetTargetFPS(FRAME_RATE);

    //SET ATEXIT: Basically, set what exit() calls.
    atexit(game_shutdown);

    //Load all textures. This is where a loading screen would come in handy.
    texture_load_all();
    sound_load_all();
    music_load_all();
    font_load();
    text_init();
    settings_init();
    level_start(&level, entities, MAX_ENTITIES);

    //Reset timer
    last_time = GetTime();

    while (!WindowShouldClose() && !should_close_game) {
        input_poll_player(&player_input);
        input_poll_ui(&ui_input);

        //While the level changes the player stands still and cannot pause or talk
        if (level_busy(&level)) {
            player_input = (PlayerInput){0};
            ui_input.pause_game = false;
            ui_input.interact = false;
        }

        //The end of the act: debug goes off, and Enter, Esc or Space go back to the menu, where Play starts again
        if (game_state == GAME_PLAYING && level_act_finished(&level)) {
            debug = false;
            ui_input.debug_mode = false;

            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_SPACE)) {
                set_menu();
            }
        }

        //While a key is being rebound, every key belongs to that
        if (widget_waiting_for_key()) {
            ui_input = (UIInput){0};
        }

        //fullscreen handler
        if (ui_input.fullscreen) {
            settings_toggle_fullscreen();
        }

        //Activate debug mode
        if (ui_input.debug_mode) {
            debug = !debug;
        }

        if(ui_input.skip_loading && game_state == GAME_LOADING){
            set_menu();
        }

        //Game pause
        if (ui_input.pause_game) {
            if (game_state == GAME_PLAYING) {
                set_paused();
            } else if (game_state == GAME_PAUSED) {
                set_playing();
            } else if (game_state == GAME_SETTINGS) {
                close_settings();
            }
        }

        if (game_state == GAME_CONVERSATION){
            conversation_click(&level.conversation, canvas_get_transform());
        }

        //Interact: standing by a sign starts its conversation, and the next press moves it on.
        //else if, so the press that opens a conversation does not also advance it
        if (ui_input.interact) {
            if (game_state == GAME_PLAYING) {
                const ConversationDef *conversation_def = level_interactable_at(&level, level_interact_reach(player));

                if (conversation_def != NULL) {
                    level_talk(&level, conversation_def);
                    conversation_start(&level.conversation, conversation_def, &level.text);
                    set_conversation();
                }

            } else if (game_state == GAME_CONVERSATION) {
                conversation_interact(&level.conversation);

                if (!conversation_active(&level.conversation)) {
                    level_conversation_ended(&level);
                    set_playing();
                }
            }
        }

        //Pause and skip close the whole conversation. After the pause above, so this Esc does not also pause
        if (game_state == GAME_CONVERSATION && (ui_input.pause_game || ui_input.skip_loading)) {
            conversation_end(&level.conversation);
            level_conversation_ended(&level);
            set_playing();
        }

        double currentTime = GetTime();
        double delta = currentTime - last_time;

        if (delta > MAX_FRAMETIME){
            delta = MAX_FRAMETIME;
        }

        accumulator += delta;
        last_time = currentTime;

        if(game_state == GAME_PLAYING){
            while (accumulator >= tick_duration) {
                player_update(player, player_input, tick_duration, entities, MAX_ENTITIES, &level.map);
                tick_count++;
                accumulator -= tick_duration;
            }

            level_update(&level, entities, MAX_ENTITIES);

            for (int i = 0; i < MAX_ENTITIES; i++) {
                if (entities[i].active) {
                    animation_update(&entities[i], GetFrameTime());
                }
            }
        }

        if (game_state == GAME_CONVERSATION){
            conversation_update(&level.conversation, (float)delta, settings_get(SETTING_TEXT_SPEED), settings_get(SETTING_AUTOREAD));
        }

        music_update();

        //DRAWING LOGIC
        //Careful with the order: It's layered

        BeginDrawing();
        ClearBackground(BLACK);
        
        //Update camera
        camera_update(&camera, player, level.pixel_w, level.pixel_h);

        switch (game_state) {
            case GAME_MENU: {
                game_menu_draw(start_game, open_settings, close_game);
                break;
            }

            case GAME_PLAYING: {
                game_draw(entities, MAX_ENTITIES, debug, &camera, &level.map);
                level_draw_npc_names(&level, &camera);
                level_draw_markers(&level, &camera);

                if (level_interactable_at(&level, level_interact_reach(player)) != NULL){
                    game_interact_hint_draw(player, &camera);
                }

                level_draw_transition(&level);
                break;
            }

            case GAME_CONVERSATION: {
                game_draw(entities, MAX_ENTITIES, debug, &camera, &level.map);
                level_draw_npc_names(&level, &camera);
                conversation_draw(&level.conversation, canvas_get_transform());
                break;
            }

            case GAME_PAUSED: {
                game_pause_draw(entities, MAX_ENTITIES, debug, &camera, &level.map, set_playing, open_settings, set_menu);
                break;
            }
            case GAME_LOADING: {
                game_load_draw(set_menu);
                break;
            }
            case GAME_SETTINGS: {
                bool opened_from_pause = (state_before_settings == GAME_PAUSED);
                game_settings_draw(entities, MAX_ENTITIES, debug, &camera, &level.map, opened_from_pause, close_settings);
                break;
            }
        }   

        //Brightness: a black veil over everything
        float brightness = MIN_BRIGHTNESS + (1.0f - MIN_BRIGHTNESS) * settings_get(SETTING_BRIGHTNESS) / 100.0f;
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 1.0f - brightness));

        //Debug overlay goes last, on top of everything
        if (debug) {
            bool world_on_screen = game_state == GAME_PLAYING || game_state == GAME_CONVERSATION || game_state == GAME_PAUSED;

            if (game_state == GAME_SETTINGS && state_before_settings == GAME_PAUSED) {
                world_on_screen = true;
            }

            if (world_on_screen) {
                level_draw_debug(&level, &camera);
            }

            debug_draw(player, tick_count);
        }

        EndDrawing();
    }
    level_unload(&level);
    //also calls exit()
    return 0;
}

void game_shutdown(void){
    texture_unload_all();
    sound_unload_all();
    music_unload_all();
    font_unload();

    CloseAudioDevice();
    CloseWindow();
}

void close_game(void){
    should_close_game = true;
}

//Play in the menu. After the end of the act it starts the act again from the beginning: clues, level and player
void start_game(void){
    if (level.act_ending) {
        level_unload(&level);
        entities[0] = player_init();
        level_start(&level, entities, MAX_ENTITIES);
    }

    set_playing();
}

void set_playing(void){
    last_time = GetTime();
    accumulator = 0;
    game_state = GAME_PLAYING;
    music_play(level.music, MUSIC_FADE_SECONDS);
    music_duck(false);
}
void set_paused(void){
    last_time = GetTime();
    accumulator = 0;
    game_state = GAME_PAUSED;
    music_duck(true);
}
void set_menu(void){
    last_time = GetTime();
    accumulator = 0;
    game_state = GAME_MENU;
    music_play(MUSIC_MENU, MUSIC_FADE_SECONDS);
    music_duck(false);
}
void set_conversation(void){
    last_time = GetTime();
    accumulator = 0;
    game_state = GAME_CONVERSATION;
}
void open_settings(void){
    //Whatever was left unapplied last time is thrown away
    settings_discard();
    state_before_settings = game_state;
    game_state = GAME_SETTINGS;
}
void close_settings(void){
    game_state = state_before_settings;
}
