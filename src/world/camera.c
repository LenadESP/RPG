#include "camera.h"
#include "raylib.h"
#include "entity.h"

#include "defines.h"

#include <math.h>

void camera_update(Camera2D *camera, const Entity *player, int map_w, int map_h){
    //ZOOM LOGIC
    int zoom_x = GetScreenWidth() / VIRTUAL_W;
    int zoom_y = GetScreenHeight() / VIRTUAL_H;
    int zoom = (zoom_x < zoom_y) ? zoom_x : zoom_y;
    if (zoom < 1) {
        zoom = 1;
    }

    //Half of the viewport, in world units
    float half_view_h = (GetScreenHeight()/2.0f) / zoom;
    float half_view_w = (GetScreenWidth()/2.0f) / zoom;


    //Set and clamp target
    float target_x = player->x;
    float target_y = player->y - player->hb_h / 2.0f;

    if (target_x < half_view_w) {
        target_x = half_view_w;
    }
    if (target_x > map_w - half_view_w) {
        target_x = map_w - half_view_w;
    }

    if (target_y < half_view_h) {
        target_y = half_view_h;
    }
    if (target_y > map_h - half_view_h) {
        target_y = map_h - half_view_h;
    }

    //idk what ts does but it fixes stripping so it must me important ig.
    target_x = floorf(target_x * zoom) / zoom;
    target_y = floorf(target_y * zoom) / zoom;
    
    //CAMERA LOGIC
    *camera = (Camera2D){
        (Vector2){ floorf(GetScreenWidth() / 2.0f), floorf(GetScreenHeight() / 2.0f) }, //offset
        (Vector2) {target_x, target_y}, //middle of player
        0.0f, //Rotation
        (float)zoom
    };

}

Rectangle camera_visible_rect(Camera2D camera){
    Vector2 top_left = GetScreenToWorld2D((Vector2){ 0, 0 }, camera);
    Vector2 bottom_right = GetScreenToWorld2D((Vector2){ GetScreenWidth(), GetScreenHeight() }, camera);

    return (Rectangle){ top_left.x, top_left.y, bottom_right.x - top_left.x, bottom_right.y - top_left.y };
}