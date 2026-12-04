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
    "VALDORIA_PLAZA_WELL_7",
    "VALDORIA_PLAZA_WELL_8",
    "VALDORIA_PLAZA_WELL_9",
};

static const char *const elara_well_speakers[] = {
    "VALDORIA_PLAZA_SPEAKER_AREN",
    "VALDORIA_PLAZA_SPEAKER_ELARA",
    "VALDORIA_PLAZA_SPEAKER_AREN",
    "VALDORIA_PLAZA_SPEAKER_ELARA",
    "VALDORIA_PLAZA_SPEAKER_AREN",
    "VALDORIA_PLAZA_SPEAKER_ELARA",
    "VALDORIA_PLAZA_SPEAKER_AREN",
    "VALDORIA_PLAZA_SPEAKER_ELARA",
    "VALDORIA_PLAZA_SPEAKER_ELARA",
};

static const ConversationDef elara_well = {
    .keys = elara_well_keys,
    .line_count = sizeof(elara_well_keys) / sizeof(elara_well_keys[0]),
    .speakers = elara_well_speakers,
    .clue = CLUE_WELL,
};

static const char *const bakery_keys[] = {
    "VALDORIA_PLAZA_BAKERY_1",
    "VALDORIA_PLAZA_BAKERY_2",
    "VALDORIA_PLAZA_BAKERY_3",
    "VALDORIA_PLAZA_BAKERY_4",
    "VALDORIA_PLAZA_BAKERY_5",
};

//A NULL speaker is the narrator
static const char *const bakery_speakers[] = {
    NULL,
    NULL,
    NULL,
    NULL,
    "VALDORIA_PLAZA_SPEAKER_AREN",
};

static const ConversationDef bakery_diary = {
    .keys = bakery_keys,
    .line_count = sizeof(bakery_keys) / sizeof(bakery_keys[0]),
    .speakers = bakery_speakers,
    .clue = CLUE_BAKERY,
};

static const char *const school_keys[] = {
    "VALDORIA_PLAZA_SCHOOL_1",
    "VALDORIA_PLAZA_SCHOOL_2",
    "VALDORIA_PLAZA_SCHOOL_3",
    "VALDORIA_PLAZA_SCHOOL_4",
    "VALDORIA_PLAZA_SCHOOL_5",
    "VALDORIA_PLAZA_SCHOOL_6",
};

static const char *const school_speakers[] = {
    NULL,
    NULL,
    NULL,
    "VALDORIA_PLAZA_SPEAKER_AREN",
    NULL,
    "VALDORIA_PLAZA_SPEAKER_VOICE",
};

static const ConversationDef school_drawing = {
    .keys = school_keys,
    .line_count = sizeof(school_keys) / sizeof(school_keys[0]),
    .speakers = school_speakers,
    .clue = CLUE_SCHOOL,
};

static const char *const ruins_locked_keys[] = {
    "VALDORIA_PLAZA_RUINS_LOCKED_1",
    "VALDORIA_PLAZA_RUINS_LOCKED_2",
    "VALDORIA_PLAZA_RUINS_LOCKED_3",
    "VALDORIA_PLAZA_RUINS_LOCKED_4",
};

static const char *const ruins_locked_speakers[] = {
    NULL,
    NULL,
    "VALDORIA_PLAZA_SPEAKER_AREN",
    "VALDORIA_PLAZA_SPEAKER_AREN",
};

static const ConversationDef ruins_locked = {
    .keys = ruins_locked_keys,
    .line_count = sizeof(ruins_locked_keys) / sizeof(ruins_locked_keys[0]),
    .speakers = ruins_locked_speakers,
};

static const char *const ruins_keys[] = {
    "VALDORIA_PLAZA_RUINS_1",
    "VALDORIA_PLAZA_RUINS_2",
    "VALDORIA_PLAZA_RUINS_3",
    "VALDORIA_PLAZA_RUINS_4",
    "VALDORIA_PLAZA_RUINS_5",
    "VALDORIA_PLAZA_RUINS_6",
    "VALDORIA_PLAZA_RUINS_7",
    "VALDORIA_PLAZA_RUINS_8",
    "VALDORIA_PLAZA_RUINS_9",
    "VALDORIA_PLAZA_RUINS_10",
    "VALDORIA_PLAZA_RUINS_11",
    "VALDORIA_PLAZA_RUINS_12",
};

static const char *const ruins_speakers[] = {
    NULL,
    "VALDORIA_PLAZA_SPEAKER_AREN",
    NULL,
    "VALDORIA_PLAZA_SPEAKER_VOICE",
    "VALDORIA_PLAZA_SPEAKER_OTHER_VOICE",
    NULL,
    "VALDORIA_PLAZA_SPEAKER_ELARA",
    "VALDORIA_PLAZA_SPEAKER_AREN",
    "VALDORIA_PLAZA_SPEAKER_ELARA",
    NULL,
    "VALDORIA_PLAZA_SPEAKER_ELARA",
    "VALDORIA_PLAZA_SPEAKER_AREN",
};

//The last scene of the act: after its last line the bell rings and the veil falls
static const ConversationDef ruins_mechanism = {
    .keys = ruins_keys,
    .line_count = sizeof(ruins_keys) / sizeof(ruins_keys[0]),
    .speakers = ruins_speakers,
    .ends_act = true,
};

//The sign just south of the bridge over the river
static const char *const river_sign_keys[] = {
    "VALDORIA_PLAZA_RIVER_SIGN_1",
};

static const ConversationDef river_sign = {
    .keys = river_sign_keys,
    .line_count = sizeof(river_sign_keys) / sizeof(river_sign_keys[0]),
    .speakers = NULL,
};

//The sign on the east side of the plaza
static const char *const plaza_sign_keys[] = {
    "VALDORIA_PLAZA_PLAZA_SIGN_1",
};

static const ConversationDef plaza_sign = {
    .keys = plaza_sign_keys,
    .line_count = sizeof(plaza_sign_keys) / sizeof(plaza_sign_keys[0]),
    .speakers = NULL,
};

//The sign by the south entrance
static const char *const entrance_sign_keys[] = {
    "VALDORIA_PLAZA_ENTRANCE_SIGN_1",
};

static const ConversationDef entrance_sign = {
    .keys = entrance_sign_keys,
    .line_count = sizeof(entrance_sign_keys) / sizeof(entrance_sign_keys[0]),
    .speakers = NULL,
};

//She only stands, so the walk uses the idle too
static const AnimationSet elara_animations = {
    .states = {
        [ANIM_IDLE] = { TEX_NPC_ELARA_IDLE, NPC_IDLE_FPS },
        [ANIM_WALK] = { TEX_NPC_ELARA_IDLE, NPC_IDLE_FPS },
    }
};

//Each building's area is its door tile (solid) plus the tile of ground in front of it, so it never reaches the areas next to it.
//The "!" sits over the door itself, with its bottom on the bottom of the door tile.
//Bakery: the house with the bread sign, west of the north road, door at column 36, row 32.
//School: the big wooden house, east of the north road, door at column 53, row 32.
//Bell tower ruins: at the north end of the road, door at column 43, row 15.
//Each sign's area is its Props tile 32 plus one tile on every side, like the signs of camino_sur, and the "!" sits on the top middle of the sign tile.
//River sign: column 48, row 61. Plaza sign: column 57, row 34. Entrance sign: column 47, row 86
static const Interactable valdoria_plaza_interactables[] = {
    { {47 * TILE_SIZE, 60 * TILE_SIZE, 3 * TILE_SIZE, 3 * TILE_SIZE}, {48 * TILE_SIZE + TILE_SIZE / 2, 61 * TILE_SIZE}, &river_sign, NULL },
    { {56 * TILE_SIZE, 33 * TILE_SIZE, 3 * TILE_SIZE, 3 * TILE_SIZE}, {57 * TILE_SIZE + TILE_SIZE / 2, 34 * TILE_SIZE}, &plaza_sign, NULL },
    { {46 * TILE_SIZE, 85 * TILE_SIZE, 3 * TILE_SIZE, 3 * TILE_SIZE}, {47 * TILE_SIZE + TILE_SIZE / 2, 86 * TILE_SIZE}, &entrance_sign, NULL },
    { {36 * TILE_SIZE, 32 * TILE_SIZE, TILE_SIZE, 2 * TILE_SIZE}, {36 * TILE_SIZE + TILE_SIZE / 2, 33 * TILE_SIZE}, &bakery_diary, NULL },
    { {53 * TILE_SIZE, 32 * TILE_SIZE, TILE_SIZE, 2 * TILE_SIZE}, {53 * TILE_SIZE + TILE_SIZE / 2, 33 * TILE_SIZE}, &school_drawing, NULL },
    { {43 * TILE_SIZE, 15 * TILE_SIZE, TILE_SIZE, 2 * TILE_SIZE}, {43 * TILE_SIZE + TILE_SIZE / 2, 16 * TILE_SIZE}, &ruins_locked, &ruins_mechanism },
};

//Elara stands on the tile right of the well (the well is the Props tile 38 at column 45, row 39): the middle of column 46, feet at the bottom of row 39
static const NpcDef valdoria_plaza_npcs[] = {
    { 46 * TILE_SIZE + TILE_SIZE / 2, 40 * TILE_SIZE, &elara_animations, &elara_well, "VALDORIA_PLAZA_NPC_ELARA_NAME" },
};

//South edge: the walkable tiles of the last row (89) are columns 42..48. Lands just below camino_sur's north exit
static const LevelExit valdoria_plaza_exits[] = {
    { {42 * TILE_SIZE, 89 * TILE_SIZE, 7 * TILE_SIZE, TILE_SIZE}, &LEVEL_CAMINO_SUR, 328.0f, 40.0f },
};

const LevelDef LEVEL_VALDORIA_PLAZA = {
    .layers = valdoria_plaza_layers,
    .layer_count = sizeof(valdoria_plaza_layers) / sizeof(valdoria_plaza_layers[0]),
    .layer_cut = 7,
    .collision_path = "assets/Maps/valdoria_plaza/valdoria_plaza_Collision.csv",
    .music = MUSIC_VALDORIA_PLAZA,
    .player_x = 720.0f, //the same place camino_sur's exit lands on, on the south road
    .player_y = 1380.0f,
    .text_path = "assets/Text/act_1/valdoria_plaza.csv",
    .interactables = valdoria_plaza_interactables,
    .interactable_count = sizeof(valdoria_plaza_interactables) / sizeof(valdoria_plaza_interactables[0]),
    .npcs = valdoria_plaza_npcs,
    .npc_count = sizeof(valdoria_plaza_npcs) / sizeof(valdoria_plaza_npcs[0]),
    .exits = valdoria_plaza_exits,
    .exit_count = sizeof(valdoria_plaza_exits) / sizeof(valdoria_plaza_exits[0]),
};
