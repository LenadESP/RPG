#include "level.h"
#include "level_camino_sur.h"
#include "collision.h"
#include "defines.h"

#include <stddef.h>

static void level_load(Level *level, const LevelDef *def){
    map_load(&level->map, def->layers, def->layer_count, def->layer_cut, def->collision_path);

    level->pixel_w = level->map.width * TILE_SIZE;
    level->pixel_h = level->map.height * TILE_SIZE;
    level->music = def->music;

    if (def->text_path != NULL) {
        text_bank_load(&level->text, def->text_path);
    } else {
        level->text = (TextBank){0};
    }

    level->interactables = def->interactables;
    level->interactable_count = def->interactable_count;

    level->exits = def->exits;
    level->exit_count = def->exit_count;
}

//Done at full black: the old level goes, the new one comes with its music
static void change_level(Level *level, Entity *player){
    const LevelDef *def = level->next;

    level_unload(level);
    level_load(level, def);

    player->x = def->player_x;
    player->y = def->player_y;

    music_play(level->music, MUSIC_FADE_SECONDS);
    level->next = NULL;
}

void level_start(Level *level, Entity *player){
    const LevelDef *def = &LEVEL_CAMINO_SUR;

    level_load(level, def);

    player->x = def->player_x;
    player->y = def->player_y;
}

void level_unload(Level *level){
    conversation_end(&level->conversation);

    map_unload(&level->map);
    text_bank_unload(&level->text);

    level->pixel_w = 0;
    level->pixel_h = 0;
}

void level_update(Level *level, Entity *player){
    if (level->fade == LEVEL_FADE_NONE) {
        Rectangle box = collision_rect(player);

        for (int i = 0; i < level->exit_count; i++) {
            if (CheckCollisionRecs(box, level->exits[i].area)) {
                level->next = level->exits[i].target;
                level->fade = LEVEL_FADE_OUT;
                break;
            }
        }
        return;
    }

    float step = GetFrameTime() / LEVEL_FADE_SECONDS;

    if (level->fade == LEVEL_FADE_OUT) {
        level->fade_alpha += step;

        if (level->fade_alpha >= 1.0f) {
            level->fade_alpha = 1.0f;
            change_level(level, player);
            level->fade = LEVEL_FADE_IN;
        }
    } else {
        level->fade_alpha -= step;

        if (level->fade_alpha <= 0.0f) {
            level->fade_alpha = 0.0f;
            level->fade = LEVEL_FADE_NONE;
        }
    }
}

void level_draw_transition(const Level *level){
    if (level->fade == LEVEL_FADE_NONE) {
        return;
    }

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, level->fade_alpha));
}

bool level_busy(const Level *level){
    return level->fade != LEVEL_FADE_NONE;
}

Rectangle level_interact_reach(const Entity *player){
    Rectangle box = collision_rect(player);

    return (Rectangle){box.x - INTERACT_REACH, box.y - INTERACT_REACH, box.width + INTERACT_REACH * 2, box.height + INTERACT_REACH * 2};
}

const ConversationDef *level_interactable_at(const Level *level, Rectangle box){
    for (int i = 0; i < level->interactable_count; i++) {
        if (CheckCollisionRecs(box, level->interactables[i].area)) {
            return level->interactables[i].conversation;
        }
    }

    return NULL;
}
