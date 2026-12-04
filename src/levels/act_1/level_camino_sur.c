#include "level_camino_sur.h"
#include "level_valdoria_plaza.h"

#include <stddef.h>

static const LayerDef camino_sur_layers[] = {
    { "assets/Maps/camino_sur/camino_sur_Ground.csv", TEX_TILESET_FLOOR        },
    { "assets/Maps/camino_sur/camino_sur_Decor.csv",  TEX_TILESET_FLOOR_DETAIL },
    { "assets/Maps/camino_sur/camino_sur_Props.csv",  TEX_TILESET_ELEMENT  },
    { "assets/Maps/camino_sur/camino_sur_Trees.csv",  TEX_TILESET_NATURE  },
    { "assets/Maps/camino_sur/camino_sur_AbovePlayer.csv", TEX_TILESET_NATURE},
};

//The first sign, by the spawn: new wood. A NULL speaker is the narrator
static const char *const camino_sur_sign_keys[] = {
    "CAMINO_SUR_SIGN_1",
    "CAMINO_SUR_SIGN_2",
};

static const char *const camino_sur_sign_speakers[] = {
    NULL,
    "CAMINO_SUR_SPEAKER_AREN",
};

static const ConversationDef camino_sur_sign = {
    .keys = camino_sur_sign_keys,
    .line_count = sizeof(camino_sur_sign_keys) / sizeof(camino_sur_sign_keys[0]),
    .speakers = camino_sur_sign_speakers,
};

//The second sign, by the exit: says the same, but it is much older
static const char *const camino_sur_old_sign_keys[] = {
    "CAMINO_SUR_OLD_SIGN_1",
    "CAMINO_SUR_OLD_SIGN_2",
    "CAMINO_SUR_OLD_SIGN_3",
};

static const char *const camino_sur_old_sign_speakers[] = {
    NULL,
    NULL,
    "CAMINO_SUR_SPEAKER_AREN",
};

static const ConversationDef camino_sur_old_sign = {
    .keys = camino_sur_old_sign_keys,
    .line_count = sizeof(camino_sur_old_sign_keys) / sizeof(camino_sur_old_sign_keys[0]),
    .speakers = camino_sur_old_sign_speakers,
};

//Each sign is a Props tile 32 (solid). Its area is that tile plus one tile on every side, so it reaches the ground around it.
//The "!" sits on the top middle of the sign tile itself. First sign: column 23, row 47. Old sign: column 18, row 12
static const Interactable camino_sur_interactables[] = {
    { {22 * TILE_SIZE, 46 * TILE_SIZE, 3 * TILE_SIZE, 3 * TILE_SIZE}, {23 * TILE_SIZE + TILE_SIZE / 2, 47 * TILE_SIZE}, &camino_sur_sign, NULL },
    { {17 * TILE_SIZE, 11 * TILE_SIZE, 3 * TILE_SIZE, 3 * TILE_SIZE}, {18 * TILE_SIZE + TILE_SIZE / 2, 12 * TILE_SIZE}, &camino_sur_old_sign, NULL },
};

//North edge: the walkable tiles of row 0 are columns 16..24. Lands at Valdoria's south entrance
static const LevelExit camino_sur_exits[] = {
    { {16 * TILE_SIZE, 0, 9 * TILE_SIZE, TILE_SIZE}, &LEVEL_VALDORIA_PLAZA, 720.0f, 1380.0f },
};

const LevelDef LEVEL_CAMINO_SUR = {
    .layers = camino_sur_layers,
    .layer_count = sizeof(camino_sur_layers) / sizeof(camino_sur_layers[0]),
    .layer_cut = 4,
    .collision_path = "assets/Maps/camino_sur/camino_sur_Collision.csv",
    .music = MUSIC_CAMINO_SUR,
    .player_x = 327.0f,
    .player_y = 846.0f,
    .text_path = "assets/Text/act_1/camino_sur.csv",
    .interactables = camino_sur_interactables,
    .interactable_count = sizeof(camino_sur_interactables) / sizeof(camino_sur_interactables[0]),
    .exits = camino_sur_exits,
    .exit_count = sizeof(camino_sur_exits) / sizeof(camino_sur_exits[0]),
};
