#ifndef ANIMATION_H
#define ANIMATION_H

#include "raylib.h"
#include "texture.h"

typedef enum {
    ANIM_IDLE,
    ANIM_WALK,
    ANIM_COUNT
} AnimationState;

// Column index in the sprite sheet equals the value of the direction, rows are the frames
typedef enum {
    DIR_DOWN,
    DIR_UP,
    DIR_LEFT,
    DIR_RIGHT,
    DIR_COUNT
} Direction;

typedef struct {
    TextureId texture_id;
    float frames_per_second;
} Animation;

typedef struct {
    Animation states[ANIM_COUNT];
} AnimationSet;

struct Entity;

TextureAsset animation_texture(const struct Entity *e);
Rectangle animation_frame_rect(const struct Entity *e);
void animation_update(struct Entity *e, float frame_seconds);

#endif
