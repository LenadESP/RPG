#ifndef CAMERA_H
#define CAMERA_H

#include "raylib.h"
#include "entity.h"

void camera_update(Camera2D *camera, const Entity *player, int map_w, int map_h);
Rectangle camera_visible_rect(Camera2D camera);

#endif