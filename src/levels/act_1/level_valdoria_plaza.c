#include "level_valdoria_plaza.h"
#include "level_camino_sur.h"

#include <stddef.h>

static const LayerDef valdoria_plaza_layers[] = {
    { "assets/Maps/valdoria_plaza/valdoria_plaza_Ground.csv",         TEX_TILESET_FLOOR             },
    { "assets/Maps/valdoria_plaza/valdoria_plaza_Decor.csv",          TEX_TILESET_FLOOR_DETAIL      },
    { "assets/Maps/valdoria_plaza/valdoria_plaza_Water.csv",          TEX_TILESET_WATER             },
    { "assets/Maps/valdoria_plaza/valdoria_plaza_Props.csv",          TEX_TILESET_ELEMENT           },
    { "assets/Maps/valdoria_plaza/valdoria_plaza_Buildings.csv",      TEX_TILESET_HOUSE             },
    { "assets/Maps/valdoria_plaza/valdoria_plaza_Ruins.csv",          TEX_TILESET_VILLAGE_ABANDONED },
    { "assets/Maps/valdoria_plaza/valdoria_plaza_Trees.csv",          TEX_TILESET_NATURE            },
    { "assets/Maps/valdoria_plaza/valdoria_plaza_BuildingsAbove.csv", TEX_TILESET_HOUSE             },
    { "assets/Maps/valdoria_plaza/valdoria_plaza_RuinsAbove.csv",     TEX_TILESET_VILLAGE_ABANDONED },
    { "assets/Maps/valdoria_plaza/valdoria_plaza_AbovePlayer.csv",    TEX_TILESET_NATURE            },
};

//South edge, the road at tiles 42..48 of the last row (tiles 44..46 plus 2 on each side)
static const LevelExit valdoria_plaza_exits[] = {
    { {672.0f, 1424.0f, 112.0f, 16.0f}, &LEVEL_CAMINO_SUR },
};

const LevelDef LEVEL_VALDORIA_PLAZA = {
    .layers = valdoria_plaza_layers,
    .layer_count = sizeof(valdoria_plaza_layers) / sizeof(valdoria_plaza_layers[0]),
    .layer_cut = 7,
    .collision_path = "assets/Maps/valdoria_plaza/valdoria_plaza_Collision.csv",
    .music = MUSIC_VALDORIA_PLAZA,
    .player_x = 720.0f, //provisional: Danel sets the real spawn once the map loads
    .player_y = 1380.0f,
    .text_path = NULL,
    .interactables = NULL,
    .interactable_count = 0,
    .exits = valdoria_plaza_exits,
    .exit_count = sizeof(valdoria_plaza_exits) / sizeof(valdoria_plaza_exits[0]),
};
