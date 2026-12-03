#ifndef LEVEL_H
#define LEVEL_H

#include "map.h"
#include "music.h"
#include "entity.h"
#include "text_bank.h"
#include "conversation.h"
#include "raylib.h"

//Something the player can talk to by pressing interact while standing in its area
typedef struct Interactable {
    Rectangle area;
    const ConversationDef *conversation;
} Interactable;

typedef struct LevelDef LevelDef;

//A zone that takes the player to another level when they walk into it
typedef struct LevelExit {
    Rectangle area;
    const LevelDef *target;
} LevelExit;

typedef enum {
    LEVEL_FADE_NONE,
    LEVEL_FADE_OUT,
    LEVEL_FADE_IN
} LevelFade;

struct LevelDef {
    const LayerDef *layers;
    int layer_count;
    int layer_cut;
    const char *collision_path;
    MusicId music;
    float player_x;
    float player_y;
    const char *text_path;
    const Interactable *interactables;
    int interactable_count;
    const LevelExit *exits;
    int exit_count;
};

typedef struct Level {
    Map map;
    int pixel_w;
    int pixel_h;
    MusicId music;
    TextBank text;
    const Interactable *interactables;
    int interactable_count;
    Conversation conversation;
    const LevelExit *exits;
    int exit_count;
    LevelFade fade;
    float fade_alpha;
    const LevelDef *next;
} Level;

void level_start(Level *level, Entity *player);
void level_unload(Level *level);

//Checks the exits and runs the change to the next level. Call it every frame while playing
void level_update(Level *level, Entity *player);

//The black veil of a level change, drawn over the game
void level_draw_transition(const Level *level);

//True while the level is changing: the player should not move
bool level_busy(const Level *level);

//The conversation of the first interactable the box touches, or NULL when it touches none
const ConversationDef *level_interactable_at(const Level *level, Rectangle box);

//The player's box grown by INTERACT_REACH on every side: where an interactable counts as close
Rectangle level_interact_reach(const Entity *player);

#endif
