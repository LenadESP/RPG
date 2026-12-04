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

static const char *const elara_well_keys[] = {
    "VALDORIA_PLAZA_WELL_1",
    "VALDORIA_PLAZA_WELL_2",
    "VALDORIA_PLAZA_WELL_3",
    "VALDORIA_PLAZA_WELL_4",
    "VALDORIA_PLAZA_WELL_5",
    "VALDORIA_PLAZA_WELL_6",
};

static const char *const elara_well_speakers[] = {
    "VALDORIA_PLAZA_SPEAKER_AREN",
    "VALDORIA_PLAZA_SPEAKER_ELARA",
    "VALDORIA_PLAZA_SPEAKER_AREN",
    "VALDORIA_PLAZA_SPEAKER_ELARA",
    "VALDORIA_PLAZA_SPEAKER_AREN",
    "VALDORIA_PLAZA_SPEAKER_ELARA",
};

static const ConversationDef elara_well = {
    .keys = elara_well_keys,
    .line_count = sizeof(elara_well_keys) / sizeof(elara_well_keys[0]),
    .speakers = elara_well_speakers,
};

//She only stands, so the walk uses the idle too
static const AnimationSet elara_animations = {
    .states = {
        [ANIM_IDLE] = { TEX_NPC_ELARA_IDLE, NPC_IDLE_FPS },
        [ANIM_WALK] = { TEX_NPC_ELARA_IDLE, NPC_IDLE_FPS },
    }
};

static const NpcDef valdoria_plaza_npcs[] = {
    { 727.0f, 872.0f, &elara_animations, &elara_well, "VALDORIA_PLAZA_NPC_ELARA_NAME" }, //PROVISIONAL: by the plaza's center until Danel measures the well in Tiled
};

//South edge, the road at tiles 42..48 of the last row (tiles 44..46 plus 2 on each side). Lands just below camino_sur's north exit
static const LevelExit valdoria_plaza_exits[] = {
    { {672.0f, 1424.0f, 112.0f, 16.0f}, &LEVEL_CAMINO_SUR, 328.0f, 40.0f },
};

const LevelDef LEVEL_VALDORIA_PLAZA = {
    .layers = valdoria_plaza_layers,
    .layer_count = sizeof(valdoria_plaza_layers) / sizeof(valdoria_plaza_layers[0]),
    .layer_cut = 7,
    .collision_path = "assets/Maps/valdoria_plaza/valdoria_plaza_Collision.csv",
    .music = MUSIC_VALDORIA_PLAZA,
    .player_x = 720.0f, //provisional: Danel sets the real spawn once the map loads
    .player_y = 1380.0f,
    .text_path = "assets/Text/act_1/valdoria_plaza.csv",
    .interactables = NULL,
    .interactable_count = 0,
    .npcs = valdoria_plaza_npcs,
    .npc_count = sizeof(valdoria_plaza_npcs) / sizeof(valdoria_plaza_npcs[0]),
    .exits = valdoria_plaza_exits,
    .exit_count = sizeof(valdoria_plaza_exits) / sizeof(valdoria_plaza_exits[0]),
};
