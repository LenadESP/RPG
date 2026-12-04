#ifndef DEFINES_H
#define DEFINES_H

//Defining basic variables for the game. 
//TAKEN FROM ----- MAIN.C -----
#define TICK_RATE 60
#define FRAME_RATE 60
#define MAX_FRAMETIME 0.25
#define MAX_ENTITIES 256
#define MAX_NPCS 16 //the npcs of a level take the entity slots right after the player
#define NPC_IDLE_FPS 2.0f
#define NPC_NAME_WIDTH 300.0f //the box of the name over an npc's head, in canvas pixels
#define NPC_NAME_HEIGHT 32.0f
#define MARKER_BOB_PIXELS 3.0f //the "!" over what the player can talk to goes up and down this many world pixels
#define MARKER_BOB_SPEED 4.0f //and this fast, in radians per second
#define MAX_SEEN_CONVERSATIONS 64 //the conversations already opened in the act, for the grey "!"

//TAKEN FROM ----- PLAYER.C -----
#define MAX_HEALTH 100
#define START_HEALTH 100
#define PLAYER_VEL 130
#define HB_W 8
#define HB_H 12
#define PLAYER_IDLE_FPS 2.0f
#define PLAYER_WALK_FPS 10.0f

//TAKEN FROM ----- CAMERA.C -----
#define VIRTUAL_W 240
#define VIRTUAL_H 136

//TAKEN FROM ----- MAP.H -----
#define TILE_SIZE 16

//TAKEN FROM ----- GAME.C -----
#define CANVAS_WIDTH 1672
#define CANVAS_HEIGHT 941

#define LOADING_DURATION 3.5f
#define LOADING_STRIPS 48
#define LOADING_MAX_OFFSET 140.0f

//TAKEN FROM ----- TEXT.C -----
#define FONT_LOAD_SIZE 120 //Alagard is 15px tall, so a multiple of 15 keeps its pixels square
#define TEXT_OUTLINE_WIDTH 3.0f
#define TEXT_SHADOW_OFFSET 2.0f

//TAKEN FROM ----- SETTINGS.C -----
#define SETTINGS_PATH "settings.conf"

//TAKEN FROM ----- WIDGET.C -----
#define DROPDOWN_OPTION_COUNT 3
#define SLIDER_TRACK_BORDER 6.0f
#define SLIDER_THUMB_WIDTH 30.0f
#define SLIDER_THUMB_HEIGHT 34.0f

//TAKEN FROM ----- MAIN.C (brightness) -----
#define MIN_BRIGHTNESS 0.2f //0% in the menu is this much for real, so the screen never goes black

//TAKEN FROM ----- MUSIC.C -----
#define MUSIC_FADE_SECONDS 1.0f
#define LEVEL_FADE_SECONDS 0.5f //each half of a level change: to black, then back
#define MUSIC_DUCK_VOLUME 0.3f

//TAKEN FROM ----- VOLUME.C -----
#define MIN_VOLUME_DB -40.0f

//INTERACT: how far past the player's box an interactable still counts as close enough
#define INTERACT_REACH (TILE_SIZE / 2)

//DEBUG: every coloured area of debug mode is filled this see-through, with no border. The hitboxes are only a yellow border
#define DEBUG_FILL_ALPHA 0.3f

//TAKEN FROM ----- CONVERSATION.C -----
#define CONVERSATION_TEXT_MAX 256
#define REVEAL_LETTERS_PER_SECOND_SLOW 20.0f
#define REVEAL_LETTERS_PER_SECOND_NORMAL 40.0f
#define REVEAL_LETTERS_PER_SECOND_FAST 80.0f
#define AUTOREAD_WAIT_SECONDS_SLOW 4.0f //same order as the reveal speeds
#define AUTOREAD_WAIT_SECONDS_NORMAL 2.0f
#define AUTOREAD_WAIT_SECONDS_FAST 1.0f

//TAKEN FROM ----- UI -----
#define UI_SOUND_VOLUME 0.4f

//SOUNDS OF THE STORY: the bell at the end of the act, and the conversation box opening, typing and moving on
#define BELL_SOUND_VOLUME 0.8f
#define DIALOGUE_SOUND_VOLUME 0.4f
#define DIALOGUE_TEXT_SOUND_VOLUME 0.2f
#define DIALOGUE_LETTERS_PER_SOUND 3 //the typing sound plays once every this many letters, not on each one

#endif