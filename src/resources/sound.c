#include "sound.h"
#include "volume.h"

#include "raylib.h"

typedef struct {
    const char *path;
    ChannelId channel;
} SoundDef;

static const SoundDef sound_defs[SOUND_COUNT] = {
    [SOUND_UI_ACCEPT] = {"assets/Audio/Sounds/Menu/Accept3.wav", CHANNEL_UI},
    [SOUND_UI_CANCEL] = {"assets/Audio/Sounds/Menu/Cancel2.wav", CHANNEL_UI},
    [SOUND_UI_HOVER] = {"assets/Audio/Sounds/Menu/Move1.wav", CHANNEL_UI},
    //No real bell in the pack: this one strikes once and rings for a second, the closest to a bell
    [SOUND_BELL] = {"assets/Audio/Sounds/Alert/Alert5.wav", CHANNEL_SFX},
    [SOUND_DIALOGUE_OPEN] = {"assets/Audio/Sounds/Menu/Menu6.wav", CHANNEL_DIALOGUE},
    [SOUND_DIALOGUE_TEXT] = {"assets/Audio/Sounds/Voice/Voice4.wav", CHANNEL_DIALOGUE},
    [SOUND_DIALOGUE_NEXT] = {"assets/Audio/Sounds/Menu/Move2.wav", CHANNEL_DIALOGUE}
};

static Sound sounds[SOUND_COUNT];

void sound_load_all(void){
    for (int i = 0; i < SOUND_COUNT; i++) {
        sounds[i] = LoadSound(sound_defs[i].path);

        if(!IsSoundValid(sounds[i])){
            TraceLog(LOG_WARNING, "ERROR! Asset %s could not load properly. Please check game integrity.", sound_defs[i].path);
        }
    }
}

void sound_unload_all(void){
    for (int i = 0; i < SOUND_COUNT; i++){
        if(IsSoundValid(sounds[i])){
            UnloadSound(sounds[i]);
        }
    }
}

void play_sound(SoundId id, float volume){
    if(IsSoundValid(sounds[id])){
        SetSoundVolume(sounds[id], get_channel_volume(sound_defs[id].channel) * volume);
        PlaySound(sounds[id]);
    }
}