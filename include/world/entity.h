#ifndef ENTITY_H
#define ENTITY_H

#include <stdbool.h>
#include "map.h"
#include "animation.h"

typedef struct Entity {
    float x;
    float y;
    float hb_w;
    float hb_h;
    float vel;
    float health;
    float max_health;
    AnimationState anim_state;
    Direction facing;
    float anim_time;
    const AnimationSet *animations;
    bool active;
    bool solid;
} Entity;

void entity_update(Entity *e, float dx, float dy, float dt,  Entity *entities, int count, const Map *map);
void entity_draw(const Entity *e);
Rectangle entity_sprite_rect(const Entity *e);

#endif