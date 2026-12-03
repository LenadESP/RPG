#include "volume.h"
#include "defines.h"

#include <math.h>
#include "raylib.h"

static float volumes[CHANNEL_COUNT] = {
    [CHANNEL_MASTER] = 1.0f,
    [CHANNEL_MUSIC] = 1.0f,
    [CHANNEL_SFX] = 1.0f,
    [CHANNEL_UI] = 1.0f,
    [CHANNEL_AMBIENT] = 1.0f,
    [CHANNEL_DIALOGUE] = 1.0f,
};

static float slider_to_amplitude(float slider) {
    if (slider <= 0.0f) {
        return 0.0f;
    }

    return powf(10.0f, MIN_VOLUME_DB * (1.0f - slider) / 20.0f);
}

float get_channel_volume(ChannelId channel) {
    return volumes[channel];
}

void set_channel_volume(ChannelId channel, float slider) {
    float amplitude = slider_to_amplitude(slider);

    volumes[channel] = amplitude;

    if (channel == CHANNEL_MASTER) {
        SetMasterVolume(amplitude);
    }
}