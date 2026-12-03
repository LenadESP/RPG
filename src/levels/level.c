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

    text_bank_load(&level->text, def->text_path);

    level->interactables = def->interactables;
    level->interactable_count = def->interactable_count;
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
