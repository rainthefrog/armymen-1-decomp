#ifndef AM_PLATFORM_AUDIO_H
#define AM_PLATFORM_AUDIO_H
static inline int platform_audio_sliders_on(void)
{
    static int on = -1;
    if (on < 0) {
        char v[4];
        on = GetEnvironmentVariableA("AM_ORIGINAL_AUDIO", v, sizeof v) == 0;
    }
    return on;
}

static inline int platform_audio_scale(int level, unsigned int kind, int full)
{
    unsigned int slider;
    int r;
    if (level <= 0 || !platform_audio_sliders_on())
        return level;
    slider = kind == 1 ? g_sfxVolume : kind == 8 ? g_musicVolume : g_voiceVolume;
    if (slider >= 100)
        return level;
    r = (int)((unsigned int)level * slider / 100);
    if (r == 0 && slider != 0 && full == 100)
        r = 1;
    return r;
}
#define PLATFORM_AUDIO_SCALE(level, kind) platform_audio_scale((level), (kind), 100)
#define PLATFORM_AUDIO_SCALE_FULL(level, kind) platform_audio_scale((level), (kind), 0)
#endif
