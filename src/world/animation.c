#include "animation.h"
#include "entity.h"
#include "texture.h"

#include <math.h>
#include <stddef.h>

static Animation current_animation(const struct Entity *e){
    return e->animations->states[e->anim_state];
}

TextureAsset animation_texture(const struct Entity *e){
    return texture_get(current_animation(e).texture_id);
}

Rectangle animation_frame_rect(const struct Entity *e){
    Animation animation = current_animation(e);
    TextureAsset asset = texture_get(animation.texture_id);
    int frame = (int)(e->anim_time * animation.frames_per_second) % asset.rows;

    return (Rectangle){ e->facing * asset.frame_w, frame * asset.frame_h, asset.frame_w, asset.frame_h };
}

void animation_update(struct Entity *e, float frame_seconds){
    if (e->animations == NULL) {
        return;
    }

    Animation animation = current_animation(e);
    TextureAsset asset = texture_get(animation.texture_id);
    float loop_seconds = asset.rows / animation.frames_per_second;

    e->anim_time = fmodf(e->anim_time + frame_seconds, loop_seconds);
}
