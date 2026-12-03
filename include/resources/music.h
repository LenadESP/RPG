#ifndef MUSIC_H
#define MUSIC_H

#include <stdbool.h>

typedef enum {
    MUSIC_MENU,
    MUSIC_CAMINO_SUR,
    MUSIC_VALDORIA_PLAZA,
    MUSIC_COUNT
} MusicId;

void music_load_all(void);
void music_unload_all(void);
void music_play(MusicId id, float fade_seconds);
void music_duck(bool ducked);
void music_update(void);

#endif
