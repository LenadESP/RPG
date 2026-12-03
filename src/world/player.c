#include "player.h"
#include "entity.h"
#include "input.h"
#include "texture.h"
#include "map.h"
#include "animation.h"

#include "defines.h"

#include <math.h>


static const AnimationSet player_animations = {
    .states = {
        [ANIM_IDLE] = { TEX_PLAYER_IDLE, PLAYER_IDLE_FPS },
        [ANIM_WALK] = { TEX_PLAYER_WALK, PLAYER_WALK_FPS },
    }
};

Entity player_init(void){
    Entity player = {
        .x = START_X,
        .y = START_Y,
        .hb_w = HB_W,
        .hb_h = HB_H,
        .vel = PLAYER_VEL,
        .health = START_HEALTH,
        .max_health = MAX_HEALTH,
        .active = true,
        .solid = true,
        .animations = &player_animations
    };

    return player;
}

//Picks the walk/idle state and the facing from the movement. Horizontal wins over vertical.
static void player_set_animation(Entity *p, float dx, float dy){
    AnimationState state = ANIM_IDLE;
    Direction facing = p->facing;

    if (dx < 0) {
        facing = DIR_LEFT;
    } else if (dx > 0) {
        facing = DIR_RIGHT;
    } else if (dy < 0) {
        facing = DIR_UP;
    } else if (dy > 0) {
        facing = DIR_DOWN;
    }

    if (dx != 0 || dy != 0) {
        state = ANIM_WALK;
    }

    if (state != p->anim_state || facing != p->facing) {
        p->anim_time = 0;
    }

    p->anim_state = state;
    p->facing = facing;
}

void player_update (Entity *p, PlayerInput i, float tick_duration, Entity *entities, int count, Map *map){
    float dx = 0;
    float dy = 0;

    if(i.up){
        dy = -1;
    } 
    if(i.down){
        dy = 1;
    }
    if(i.right){
        dx = 1;
    }
    if(i.left){
        dx = -1;
    }

    if(i.up && i.down){
        dy = 0;
    }

    if(i.right && i.left){
        dx = 0;
    }

    player_set_animation(p, dx, dy);

    //Normalize diagonal
    const float length = sqrtf(dx*dx + dy*dy);

    if (length > 0){
        entity_update(p, dx/length, dy/length, tick_duration, entities, count, map);
    } else {
        entity_update(p, dx, dy, tick_duration, entities, count, map);
    }
}