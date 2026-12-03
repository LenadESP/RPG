#include "level_camino_sur.h"
#include "level_valdoria_plaza.h"

static const LayerDef camino_sur_layers[] = {
    { "assets/Maps/camino_sur/camino_sur_Ground.csv", TEX_TILESET_FLOOR        },
    { "assets/Maps/camino_sur/camino_sur_Decor.csv",  TEX_TILESET_FLOOR_DETAIL },
    { "assets/Maps/camino_sur/camino_sur_Props.csv",  TEX_TILESET_ELEMENT  },
    { "assets/Maps/camino_sur/camino_sur_Trees.csv",  TEX_TILESET_NATURE  },
    { "assets/Maps/camino_sur/camino_sur_AbovePlayer.csv", TEX_TILESET_NATURE},
};

static const char *const camino_sur_sign_keys[] = {
    "CAMINO_SUR_SIGN_1",
    "CAMINO_SUR_SIGN_2",
};

static const ConversationDef camino_sur_sign = {
    camino_sur_sign_keys,
    sizeof(camino_sur_sign_keys) / sizeof(camino_sur_sign_keys[0]),
};

//Test sign: the Props tile 32 at column 23, row 47 (solid, collision tile 4)
static const Interactable camino_sur_interactables[] = {
    { {368.0f, 752.0f, 16.0f, 16.0f}, &camino_sur_sign },
};

//North edge, the road at tiles 19..21 of row 0, plus 2 tiles on each side
static const LevelExit camino_sur_exits[] = {
    { {272.0f, 0.0f, 112.0f, 16.0f}, &LEVEL_VALDORIA_PLAZA },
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
