#include "music.h"
#include "volume.h"
#include "defines.h"

#include "raylib.h"

static const char *music_paths[MUSIC_COUNT] = {
    [MUSIC_MENU] = "assets/Audio/Musics/5 - Peaceful.ogg",
    [MUSIC_CAMINO_SUR] = "assets/Audio/Musics/33 - Calm Village.ogg",
    [MUSIC_VALDORIA_PLAZA] = "assets/Audio/Musics/26 - Lost Village.ogg"
};

typedef struct {
    MusicId id;
    float volume;
    float target;
} MusicSlot;

static Music tracks[MUSIC_COUNT];
static MusicSlot current = {.id = MUSIC_COUNT};
static MusicSlot outgoing = {.id = MUSIC_COUNT};
static float active_fade_seconds;

static bool is_playable(MusicSlot slot){
    return slot.id < MUSIC_COUNT && IsMusicValid(tracks[slot.id]);
}

static void update_slot(MusicSlot *slot){
    float step = GetFrameTime() / active_fade_seconds;
    float gap = slot->target - slot->volume;

    if(gap > step){
        gap = step;
    }
    if(gap < -step){
        gap = -step;
    }
    slot->volume += gap;

    UpdateMusicStream(tracks[slot->id]);
    SetMusicVolume(tracks[slot->id], get_channel_volume(CHANNEL_MUSIC) * slot->volume);
}

void music_load_all(void){
    for (int i = 0; i < MUSIC_COUNT; i++) {
        tracks[i] = LoadMusicStream(music_paths[i]);

        if(!IsMusicValid(tracks[i])){
            TraceLog(LOG_WARNING, "ERROR! Asset %s could not load properly. Please check game integrity.", music_paths[i]);
        }
    }
}

void music_unload_all(void){
    for (int i = 0; i < MUSIC_COUNT; i++){
        if(IsMusicValid(tracks[i])){
            UnloadMusicStream(tracks[i]);
        }
    }
}

void music_play(MusicId id, float fade_seconds){
    if(current.id == id){
        return;
    }

    if(is_playable(outgoing)){
        StopMusicStream(tracks[outgoing.id]);
    }

    outgoing = current;
    outgoing.target = 0.0f;
    current = (MusicSlot){.id = id, .volume = 0.0f, .target = 1.0f};
    active_fade_seconds = fade_seconds;

    if(is_playable(current)){
        PlayMusicStream(tracks[id]);
    }
}

void music_duck(bool ducked){
    current.target = ducked ? MUSIC_DUCK_VOLUME : 1.0f;
}

void music_update(void){
    if(is_playable(current)){
        update_slot(&current);
    }

    if(!is_playable(outgoing)){
        return;
    }

    update_slot(&outgoing);
    if(outgoing.volume <= 0.0f){
        StopMusicStream(tracks[outgoing.id]);
        outgoing.id = MUSIC_COUNT;
    }
}
