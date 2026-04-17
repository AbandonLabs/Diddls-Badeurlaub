#ifndef BACKGROUND_MUSIC_H
#define BACKGROUND_MUSIC_H

#include "audio_source.h"

class BackgroundMusic {
private:
    int           track_count;
    ALuint*       track_buffers;
    AudioSource** tracks;
    int           current_track;
    double        volume;
    void cleanup();

public:
    explicit BackgroundMusic(double volume);
    ~BackgroundMusic();

    void play_random_track();
    void stop();
    void mute();
    void unmute();
};

#endif
