#include "level.h"
#include "level_camino_sur.h"
#include "collision.h"
#include "animation.h"
#include "camera.h"
#include "canvas.h"
#include "text.h"
#include "sound.h"
#include "texture.h"
#include "defines.h"

#include <stddef.h>
#include <math.h>

//The debug legend, in canvas units, hanging from the top right corner of the window
#define DEBUG_LEGEND_MARGIN 16.0f
#define DEBUG_LEGEND_WIDTH 400.0f
#define DEBUG_LEGEND_LINE_HEIGHT 40.0f
#define DEBUG_LEGEND_SQUARE_SIZE 24.0f
#define DEBUG_LEGEND_SQUARE_GAP 12.0f

//A box grown by INTERACT_REACH on every side. Growing the player's box or the other one gives the same
//touch, so debug mode grows the blue areas and the player's yellow box touching them means you can talk
static Rectangle grow_by_reach(Rectangle box){
    return (Rectangle){box.x - INTERACT_REACH, box.y - INTERACT_REACH, box.width + INTERACT_REACH * 2, box.height + INTERACT_REACH * 2};
}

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

    level->npc_count = def->npc_count;

    if (level->npc_count > MAX_NPCS) {
        TraceLog(LOG_WARNING, "A level has %d npcs, only the first %d are loaded", level->npc_count, MAX_NPCS);
        level->npc_count = MAX_NPCS;
    }

    for (int i = 0; i < level->npc_count; i++) {
        level->npcs[i].entity = (Entity){
            .x = def->npcs[i].x,
            .y = def->npcs[i].y,
            .hb_w = HB_W,
            .hb_h = HB_H,
            .anim_state = ANIM_IDLE,
            .facing = DIR_DOWN,
            .animations = def->npcs[i].animations,
            .active = true,
            .solid = true,
        };
        level->npcs[i].conversation = def->npcs[i].conversation;
        level->npcs[i].name_key = def->npcs[i].name_key;
    }

    level->exits = def->exits;
    level->exit_count = def->exit_count;
}

//The level keeps its npcs, and the world gets a copy of them in the slots after the player, so they
//collide and draw like any other entity. Slots of a bigger previous level are switched off
static void place_npcs(const Level *level, Entity *entities, int count){
    for (int i = 0; i < MAX_NPCS; i++) {
        int slot = i + 1;

        if (slot >= count) {
            break;
        }

        if (i < level->npc_count) {
            entities[slot] = level->npcs[i].entity;
        } else {
            entities[slot].active = false;
        }
    }
}

//Done at full black: the old level goes, the new one comes with its music
static void change_level(Level *level, Entity *entities, int count){
    const LevelDef *def = level->next;
    Entity *player = &entities[0];

    level_unload(level);
    level_load(level, def);
    place_npcs(level, entities, count);

    player->x = level->next_x;
    player->y = level->next_y;

    music_play(level->music, MUSIC_FADE_SECONDS);
    level->next = NULL;
}

void level_start(Level *level, Entity *entities, int count){
    const LevelDef *def = &LEVEL_CAMINO_SUR;
    Entity *player = &entities[0];

    level->clue_bakery = false;
    level->clue_school = false;
    level->clue_well = false;
    level->act_ending = false;
    level->seen_count = 0;

    //Starting again after the end of the act, the veil is still black and must go
    level->fade = LEVEL_FADE_NONE;
    level->fade_alpha = 0.0f;
    level->next = NULL;

    level_load(level, def);
    place_npcs(level, entities, count);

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

void level_update(Level *level, Entity *entities, int count){
    Entity *player = &entities[0];

    for (int i = 0; i < level->npc_count; i++) {
        animation_update(&level->npcs[i].entity, GetFrameTime());
    }

    place_npcs(level, entities, count);

    if (level->fade == LEVEL_FADE_NONE) {
        Rectangle box = collision_rect(player);

        for (int i = 0; i < level->exit_count; i++) {
            if (CheckCollisionRecs(box, level->exits[i].area)) {
                level->next = level->exits[i].target;
                level->next_x = level->exits[i].arrive_x;
                level->next_y = level->exits[i].arrive_y;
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

            //No level after the act's last scene: the veil stays black
            if (level->next == NULL) {
                return;
            }

            change_level(level, entities, count);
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

void level_draw_npc_names(Level *level, Camera2D *camera){
    Rectangle view = camera_visible_rect(*camera);
    CanvasTransform transform = canvas_get_transform();

    for (int i = 0; i < level->npc_count; i++) {
        if (level->npcs[i].name_key == NULL) {
            continue;
        }

        Rectangle sprite = entity_sprite_rect(&level->npcs[i].entity);

        if (!CheckCollisionRecs(view, sprite)) {
            continue;
        }

        //The middle of the top edge of the sprite, taken to canvas coordinates
        Vector2 head_world = {sprite.x + sprite.width / 2.0f, sprite.y};
        Vector2 head_canvas = canvas_from_screen(GetWorldToScreen2D(head_world, *camera), transform);

        Rectangle name_area = {head_canvas.x - NPC_NAME_WIDTH / 2.0f, head_canvas.y - NPC_NAME_HEIGHT, NPC_NAME_WIDTH, NPC_NAME_HEIGHT};
        text_draw(text_bank_get(&level->text, level->npcs[i].name_key), TEXT_NAMETAG, name_area, transform);
    }
}

void level_draw_transition(Level *level){
    if (level->fade == LEVEL_FADE_NONE) {
        return;
    }

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, level->fade_alpha));

    //Once the end of the act is fully black, "to be continued" in the middle of it
    if (level_act_finished(level)) {
        Rectangle whole_canvas = {0.0f, 0.0f, CANVAS_WIDTH, CANVAS_HEIGHT};
        text_draw(text_bank_get(&level->text, "VALDORIA_PLAZA_TO_BE_CONTINUED"), TEXT_BUTTON, whole_canvas, canvas_get_transform());
    }
}

static void draw_debug_legend_line(const char *text, Color color, float top_y, float left_x, CanvasTransform transform){
    float square_y = top_y + (DEBUG_LEGEND_LINE_HEIGHT - DEBUG_LEGEND_SQUARE_SIZE) / 2.0f;
    Rectangle square = {left_x, square_y, DEBUG_LEGEND_SQUARE_SIZE, DEBUG_LEGEND_SQUARE_SIZE};
    Rectangle square_screen = canvas_to_screen(square, transform);

    DrawRectangleRec(square_screen, color);
    DrawRectangleLinesEx(square_screen, 1, BLACK);

    float text_x = left_x + DEBUG_LEGEND_SQUARE_SIZE + DEBUG_LEGEND_SQUARE_GAP;
    Rectangle text_area = {text_x, top_y, DEBUG_LEGEND_WIDTH - DEBUG_LEGEND_SQUARE_SIZE - DEBUG_LEGEND_SQUARE_GAP, DEBUG_LEGEND_LINE_HEIGHT};
    text_draw(text, TEXT_LABEL, text_area, transform);
}

void level_draw_debug(const Level *level, Camera2D *camera){
    BeginMode2D(*camera);

    for (int i = 0; i < level->exit_count; i++) {
        DrawRectangleRec(level->exits[i].area, Fade(GREEN, DEBUG_FILL_ALPHA));
    }

    //The same boxes level_interactable_at checks, grown by the reach the player's box gets there
    for (int i = 0; i < level->interactable_count; i++) {
        DrawRectangleRec(grow_by_reach(level->interactables[i].area), Fade(BLUE, DEBUG_FILL_ALPHA));
    }

    for (int i = 0; i < level->npc_count; i++) {
        DrawRectangleRec(grow_by_reach(collision_rect(&level->npcs[i].entity)), Fade(BLUE, DEBUG_FILL_ALPHA));
    }

    EndMode2D();

    //The legend sticks to the window's corner, even when the canvas has black bars around it
    CanvasTransform transform = canvas_get_transform();
    Vector2 corner = canvas_from_screen((Vector2){(float)GetScreenWidth(), 0.0f}, transform);
    float left_x = corner.x - DEBUG_LEGEND_MARGIN - DEBUG_LEGEND_WIDTH;
    float top_y = corner.y + DEBUG_LEGEND_MARGIN;

    draw_debug_legend_line(text_get(TXT_DEBUG_LEGEND_EXIT), GREEN, top_y, left_x, transform);
    draw_debug_legend_line(text_get(TXT_DEBUG_LEGEND_INTERACT), BLUE, top_y + DEBUG_LEGEND_LINE_HEIGHT, left_x, transform);
    draw_debug_legend_line(text_get(TXT_DEBUG_LEGEND_HITBOX), YELLOW, top_y + DEBUG_LEGEND_LINE_HEIGHT * 2, left_x, transform);
    draw_debug_legend_line(text_get(TXT_DEBUG_LEGEND_COLLISION), RED, top_y + DEBUG_LEGEND_LINE_HEIGHT * 3, left_x, transform);
}

bool level_busy(const Level *level){
    return level->fade != LEVEL_FADE_NONE;
}

bool level_act_finished(const Level *level){
    return level->act_ending && level->fade_alpha >= 1.0f;
}

static bool conversation_seen(const Level *level, const ConversationDef *conversation){
    for (int i = 0; i < level->seen_count; i++) {
        if (level->seen[i] == conversation) {
            return true;
        }
    }

    return false;
}

void level_talk(Level *level, const ConversationDef *conversation){
    if (conversation->clue == CLUE_BAKERY) {
        level->clue_bakery = true;
    } else if (conversation->clue == CLUE_SCHOOL) {
        level->clue_school = true;
    } else if (conversation->clue == CLUE_WELL) {
        level->clue_well = true;
    }

    if (conversation->ends_act) {
        level->act_ending = true;
    }

    //Remembered once, so its "!" turns grey
    if (!conversation_seen(level, conversation) && level->seen_count < MAX_SEEN_CONVERSATIONS) {
        level->seen[level->seen_count] = conversation;
        level->seen_count++;
    }
}

void level_conversation_ended(Level *level){
    if (!level->act_ending) {
        return;
    }

    play_sound(SOUND_BELL, BELL_SOUND_VOLUME);
    level->fade = LEVEL_FADE_OUT;
}

Rectangle level_interact_reach(const Entity *player){
    return grow_by_reach(collision_rect(player));
}

static bool all_clues_found(const Level *level){
    return level->clue_bakery && level->clue_school && level->clue_well;
}

//What talking to the interactable opens right now: its second conversation once the clues are found, if it has one
static const ConversationDef *current_conversation(const Level *level, const Interactable *interactable){
    if (interactable->conversation_when_clues_found != NULL && all_clues_found(level)) {
        return interactable->conversation_when_clues_found;
    }

    return interactable->conversation;
}

const ConversationDef *level_interactable_at(const Level *level, Rectangle box){
    for (int i = 0; i < level->interactable_count; i++) {
        const Interactable *interactable = &level->interactables[i];

        if (CheckCollisionRecs(box, interactable->area)) {
            return current_conversation(level, interactable);
        }
    }

    for (int i = 0; i < level->npc_count; i++) {
        if (CheckCollisionRecs(box, collision_rect(&level->npcs[i].entity))) {
            return level->npcs[i].conversation;
        }
    }

    return NULL;
}

//An interactable is locked while it waits for the clues (the ruins), and everything is locked once the act is ending
static bool interactable_open(const Level *level, const Interactable *interactable){
    if (level->act_ending) {
        return false;
    }

    if (interactable->conversation_when_clues_found != NULL && !all_clues_found(level)) {
        return false;
    }

    return true;
}

//The "!" emote sits with the middle of its bottom on the given point of the screen, at the camera's zoom, bobbing up and down.
//Yellow until its conversation has been opened, grey after
static void draw_marker(const Level *level, const ConversationDef *conversation, Vector2 bottom_screen, float zoom){
    Texture2D emote = texture_get(TEX_UI_EMOTE_EXCLAMATION).texture;
    float width = emote.width * zoom;
    float height = emote.height * zoom;
    float bob = MARKER_BOB_PIXELS * (0.5f + 0.5f * sinf((float)GetTime() * MARKER_BOB_SPEED)) * zoom;

    Rectangle source = {0.0f, 0.0f, (float)emote.width, (float)emote.height};
    Rectangle dest = {bottom_screen.x - width / 2.0f, bottom_screen.y - height - bob, width, height};

    Color tint = YELLOW;

    if (conversation_seen(level, conversation)) {
        tint = GRAY;
    }

    DrawTexturePro(emote, source, dest, (Vector2){0.0f, 0.0f}, 0.0f, tint);
}

void level_draw_markers(Level *level, Camera2D *camera){
    Rectangle view = camera_visible_rect(*camera);

    //On the marker point of each interactable: on top of the sign, or over the door of a building.
    //Taken from the world to the screen, so it follows the camera
    for (int i = 0; i < level->interactable_count; i++) {
        const Interactable *interactable = &level->interactables[i];

        if (!interactable_open(level, interactable) || !CheckCollisionRecs(view, interactable->area)) {
            continue;
        }

        Vector2 bottom_screen = GetWorldToScreen2D(interactable->marker, *camera);
        draw_marker(level, current_conversation(level, interactable), bottom_screen, camera->zoom);
    }

    if (level->act_ending) {
        return;
    }

    //Over the head of the npc, and over its name when it has one
    float name_height_screen = NPC_NAME_HEIGHT * canvas_get_transform().scale;

    for (int i = 0; i < level->npc_count; i++) {
        Rectangle sprite = entity_sprite_rect(&level->npcs[i].entity);

        if (!CheckCollisionRecs(view, sprite)) {
            continue;
        }

        Vector2 head_world = {sprite.x + sprite.width / 2.0f, sprite.y};
        Vector2 head_screen = GetWorldToScreen2D(head_world, *camera);

        if (level->npcs[i].name_key != NULL) {
            head_screen.y -= name_height_screen;
        }

        draw_marker(level, level->npcs[i].conversation, head_screen, camera->zoom);
    }
}
