#ifndef AUDIO_SOURCE_H
#define AUDIO_SOURCE_H

#include <AL/al.h>
#include <AL/alc.h>
#include "tarloader.h"

/* Wraps a single OpenAL source.  A shared device/context is created on first use
 * and torn down by calling AudioSource::shutdown().
 *
 * Platform note: OpenAL is cross-platform.  For Windows compatibility the only
 * change needed here is an alternative audio backend (e.g. XAudio2), which
 * would replace this class entirely while keeping the same interface. */
class AudioSource {
private:
    ALuint source;
    double volume;
    bool   muted;

    static ALCdevice*  s_device;
    static ALCcontext* s_context;
    static TarArchive* s_archive;

    static int initialize();
    static ALenum al_format(short channels, short bits_per_sample);

public:
    AudioSource(ALuint buffer, bool looping = false);
    ~AudioSource();

    /* Set the media archive for loadBuffer().  Must be called before loading any sound. */
    static void set_archive(TarArchive* archive);

    /* Load a PCM WAV file from the media archive into an OpenAL buffer.
     * Returns (ALuint)-1 on failure. */
    static ALuint loadBuffer(const char* path);

    int  play();
    void stop();
    bool is_playing();
    void set_volume(double volume);
    void mute();
    void unmute();

    /* Destroy the shared OpenAL device/context.  Call once at shutdown. */
    static void shutdown();
};

#endif
