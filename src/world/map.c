#include "map.h"
#include "parser.h"
#include "texture.h"
#include "raylib.h"
#include <math.h>
#include <stdlib.h>

static const int VIEW_MARGIN_TILES = 1;

static void axis_tile_range(float start, float length, int tile_count, int *first_tile, int *last_tile){
    int first = (int)floorf(start / TILE_SIZE) - VIEW_MARGIN_TILES;
    int last = (int)floorf((start + length) / TILE_SIZE) + VIEW_MARGIN_TILES;

    if (first < 0) {
        first = 0;
    }
    if (last > tile_count - 1) {
        last = tile_count - 1;
    }

    *first_tile = first;
    *last_tile = last;
}

void map_load(Map *map, const LayerDef *defs, int count, int layer_cut, const char *collision_path){

    map->layers = malloc(count * sizeof(Layer));
    if (map->layers == NULL) {
        TraceLog(LOG_FATAL, "Error allocating memory for the layer. wtf, how u got here dude");
        return;
    }

    map->layer_cut = layer_cut;

    int *tiles = NULL;
    int width = 0;
    int height = 0;

    for (int i = 0; i < count; i++){
        char *text = LoadFileText(defs[i].path);

        if(text != NULL){
            tiles = parse_csv(text, &width, &height);
            UnloadFileText(text);

            if(tiles != NULL){

                map->layers[i].tiles = tiles;
                map->layers[i].texture = defs[i].texture;

                map->width = width;
                map->height = height;

                map->layer_amount = i+1;

            } else {
                TraceLog(LOG_FATAL, "Error loading the map, map parsing is NULL");
                break;
            }
        } else {
            TraceLog(LOG_FATAL, "Error loading the map, the file is empty or has not been found");
            break;
        }
    }

    char *collision_text = LoadFileText(collision_path);

    if (collision_text == NULL) {
        TraceLog(LOG_FATAL, "Collision layer not found: %s", collision_path);
    }

    int collision_w = 0;
    int collision_h = 0;

    map->collision = parse_csv(collision_text, &collision_w, &collision_h);
    UnloadFileText(collision_text);

    if (map->collision == NULL) {
        TraceLog(LOG_FATAL, "Collision layer failed to parse: %s", collision_path);
    }
}

void map_unload(Map *map){
    for(int i = 0; i < map->layer_amount; i++){
        free(map->layers[i].tiles);
    }

    free(map->layers);
    free(map->collision);
    map->layers = NULL;
    map->collision = NULL;

    map->width = 0;
    map->height = 0;

    map->layer_amount = 0;
}

static void draw_tiles(const Map *map, const int *tiles, TextureId texture_id, Rectangle view, Color tint){
    int first_x, last_x, first_y, last_y;
    axis_tile_range(view.x, view.width, map->width, &first_x, &last_x);
    axis_tile_range(view.y, view.height, map->height, &first_y, &last_y);

    TextureAsset asset = texture_get(texture_id);

    for (int y = first_y; y <= last_y; y++) {
        for (int x = first_x; x <= last_x; x++) {

            int tile_index = tiles[y * map->width + x];

            // Tiled writes -1 for cells that were never painted.
            if (tile_index < 0) {
                continue;
            }

            // Where this tile lives inside the tileset image.
            Rectangle source = {
                (float)((tile_index % asset.columns) * TILE_SIZE),
                (float)((tile_index / asset.columns) * TILE_SIZE),
                (float)TILE_SIZE,
                (float)TILE_SIZE
            };

            // Where it goes in the world.
            Vector2 position = {
                (float)(x * TILE_SIZE),
                (float)(y * TILE_SIZE)
            };

            DrawTextureRec(asset.texture, source, position, tint);
        }
    }
}

void map_draw(const Map *map, int first, int end_layer, Rectangle view){
    for (int layer_index = first; layer_index < end_layer; layer_index++) {
        const Layer *layer = &map->layers[layer_index];
        draw_tiles(map, layer->tiles, layer->texture, view, WHITE);
    }
}

//Debug only: every solid cell filled in see-through red, the whole cell, the same way map_is_solid sees it
void map_draw_collision(const Map *map, Rectangle view){
    int first_x, last_x, first_y, last_y;
    axis_tile_range(view.x, view.width, map->width, &first_x, &last_x);
    axis_tile_range(view.y, view.height, map->height, &first_y, &last_y);

    for (int y = first_y; y <= last_y; y++) {
        for (int x = first_x; x <= last_x; x++) {
            if (map->collision[y * map->width + x] < 0) {
                continue;
            }

            Rectangle cell = {(float)(x * TILE_SIZE), (float)(y * TILE_SIZE), (float)TILE_SIZE, (float)TILE_SIZE};
            DrawRectangleRec(cell, Fade(RED, DEBUG_FILL_ALPHA));
        }
    }
}

/* Anything outside the map counts as solid, so the player cannot walk
   off the edge and we do not need border barriers. */
bool map_is_solid(const Map *map, int tile_x, int tile_y){
    if (tile_x < 0 || tile_x >= map->width) {
        return true;
    }
    if (tile_y < 0 || tile_y >= map->height) {
        return true;
    }

    return map->collision[tile_y * map->width + tile_x] >= 0;
}