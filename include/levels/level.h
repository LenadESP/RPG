#ifndef LEVEL_H
#define LEVEL_H

#include "map.h"
#include "music.h"
#include "entity.h"
#include "text_bank.h"
#include "conversation.h"
#include "defines.h"
#include "raylib.h"

//Something the player can talk to by pressing interact while standing in its area
typedef struct Interactable {
    Rectangle area;
    const ConversationDef *conversation;
} Interactable;

//Where a character of the level stands, how it looks and what it says when the player talks to it.
//name_key is the key of its name in the level's text file, NULL for a character with no name over its head
typedef struct NpcDef {
    float x;
    float y;
    const AnimationSet *animations;
    const ConversationDef *conversation;
    const char *name_key;
} NpcDef;

//A character of the level: its entity moves, collides and draws like the player's
typedef struct Npc {
    Entity entity;
    const ConversationDef *conversation;
    const char *name_key;
} Npc;

typedef struct LevelDef LevelDef;

//A zone that takes the player to another level when they walk into it, and where they land there
typedef struct LevelExit {
    Rectangle area;
    const LevelDef *target;
    float arrive_x;
    float arrive_y;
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
    const NpcDef *npcs;
    int npc_count;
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
    Npc npcs[MAX_NPCS];
    int npc_count;
    Conversation conversation;
    const LevelExit *exits;
    int exit_count;
    LevelFade fade;
    float fade_alpha;
    const LevelDef *next;
    float next_x;
    float next_y;
} Level;

//entities is the whole world: the player in slot 0, the level's npcs in the slots after it
void level_start(Level *level, Entity *entities, int count);
void level_unload(Level *level);

//Checks the exits, runs the change to the next level and keeps the npcs in the world. Call it every frame while playing
void level_update(Level *level, Entity *entities, int count);

//The names over the heads of the npcs that have one. Draw it after the game and before any box or veil
void level_draw_npc_names(Level *level, Camera2D *camera);

//The black veil of a level change, drawn over the game
void level_draw_transition(const Level *level);

//Debug only: the exits in green, the areas where the player can talk in blue, and a legend of every debug colour in the top right corner
void level_draw_debug(const Level *level, Camera2D *camera);

//True while the level is changing: the player should not move
bool level_busy(const Level *level);

//The conversation of the first interactable or npc the box touches, or NULL when it touches none
const ConversationDef *level_interactable_at(const Level *level, Rectangle box);

//The player's box grown by INTERACT_REACH on every side: where an interactable counts as close
Rectangle level_interact_reach(const Entity *player);

#endif
