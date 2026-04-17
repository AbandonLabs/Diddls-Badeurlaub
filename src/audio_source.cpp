#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio_source.h"

/* ---- Static members ---- */
ALCdevice*  AudioSource::s_device  = nullptr;
ALCcontext* AudioSource::s_context = nullptr;
TarArchive* AudioSource::s_archive = nullptr;

/* ---- Minimal RIFF/WAV parser ---- */

struct WavInfo {
    short        channels;
    int          sample_rate;
    short        bits_per_sample;
    const char*  data_ptr;   /* points into the caller's raw buffer */
    unsigned int data_size;
};

static bool parse_wav(const char* buf, size_t buf_size, WavInfo* out) {
    if (buf_size < 44)
        return false;
    if (memcmp(buf, "RIFF", 4) != 0 || memcmp(buf + 8, "WAVE", 4) != 0)
        return false;

    out->channels        = 0;
    out->sample_rate     = 0;
    out->bits_per_sample = 0;
    out->data_ptr        = nullptr;
    out->data_size       = 0;

    size_t pos = 12;
    while (pos + 8 <= buf_size) {
        unsigned int chunk_size = 0;
        memcpy(&chunk_size, buf + pos + 4, 4);  /* little-endian */

        if (memcmp(buf + pos, "fmt ", 4) == 0 && chunk_size >= 16) {
            short fmt = 0;
            memcpy(&fmt, buf + pos + 8, 2);
            if (fmt != 1) {
                fprintf(stderr, "audio: only PCM WAV files are supported\n");
                return false;
            }
            memcpy(&out->channels,        buf + pos + 10, 2);
            memcpy(&out->sample_rate,     buf + pos + 12, 4);
            memcpy(&out->bits_per_sample, buf + pos + 22, 2);
        } else if (memcmp(buf + pos, "data", 4) == 0) {
            if (pos + 8 + chunk_size <= buf_size) {
                out->data_ptr  = buf + pos + 8;
                out->data_size = chunk_size;
            }
        }

        pos += 8 + (size_t)chunk_size;
        if (chunk_size & 1u) pos++;  /* word-align */
    }

    return out->data_ptr != nullptr && out->channels > 0;
}

/* ---- AudioSource static helpers ---- */

ALenum AudioSource::al_format(short channels, short bits) {
    if (channels == 1)
        return (bits == 16) ? AL_FORMAT_MONO16   : AL_FORMAT_MONO8;
    else
        return (bits == 16) ? AL_FORMAT_STEREO16 : AL_FORMAT_STEREO8;
}

int AudioSource::initialize() {
    if (!s_device) {
        /* Prefer PulseAudio or ALSA over PipeWire to avoid pw.conf warnings
         * when PipeWire client config files are absent. */
        if (!getenv("ALSOFT_DRIVERS"))
            setenv("ALSOFT_DRIVERS", "pulse,alsa,oss,null", 0);
        s_device = alcOpenDevice(nullptr);
        if (!s_device)
            return -1;
    }
    if (!s_context) {
        s_context = alcCreateContext(s_device, nullptr);
        if (!alcMakeContextCurrent(s_context))
            return -1;
    }
    return 0;
}

void AudioSource::set_archive(TarArchive* archive) {
    s_archive = archive;
}

/* ---- Buffer loading ---- */

ALuint AudioSource::loadBuffer(const char* path) {
    initialize();

    size_t raw_size = 0;
    void*  raw = tar_load(s_archive, path, &raw_size);
    if (!raw) {
        fprintf(stderr, "audio: cannot find '%s'\n", path);
        return (ALuint)-1;
    }

    WavInfo wav;
    if (!parse_wav((const char*)raw, raw_size, &wav)) {
        fprintf(stderr, "audio: failed to parse WAV '%s'\n", path);
        free(raw);
        return (ALuint)-1;
    }

    ALuint buffer;
    alGetError();
    alGenBuffers(1, &buffer);
    if (alGetError() != AL_NO_ERROR) {
        free(raw);
        return (ALuint)-1;
    }

    alBufferData(buffer, al_format(wav.channels, wav.bits_per_sample),
                 wav.data_ptr, (ALsizei)wav.data_size, (ALsizei)wav.sample_rate);
    if (alGetError() != AL_NO_ERROR) {
        alDeleteBuffers(1, &buffer);
        free(raw);
        return (ALuint)-1;
    }

    free(raw);
    return buffer;
}

/* ---- Playback ---- */

AudioSource::AudioSource(ALuint buffer, bool looping) {
    source = 0;
    volume = 1.0;
    muted  = false;
    if (buffer == 0 || buffer == (ALuint)-1)
        return;
    if (initialize() != 0)
        return;

    alGetError();
    alGenSources(1, &source);
    if (alGetError() != AL_NO_ERROR) {
        source = 0;
        return;
    }
    alSourcei(source, AL_LOOPING, looping ? AL_TRUE : AL_FALSE);
    alSourcei(source, AL_BUFFER,  (ALint)buffer);
}

AudioSource::~AudioSource() {
    if (source)
        alDeleteSources(1, &source);
}

int AudioSource::play() {
    if (!s_device || !s_context || !source)
        return -1;
    alGetError();
    alSourcePlay(source);
    volume = 1.0;
    muted  = false;
    return (alGetError() == AL_NO_ERROR) ? 0 : -1;
}

void AudioSource::stop() {
    if (source)
        alSourceStop(source);
}

bool AudioSource::is_playing() {
    ALint state = AL_STOPPED;
    alGetSourcei(source, AL_SOURCE_STATE, &state);
    return state == AL_PLAYING;
}

void AudioSource::set_volume(double vol) {
    volume = vol;
    if (source && !muted)
        alSourcef(source, AL_GAIN, (ALfloat)vol);
}

void AudioSource::mute() {
    if (source)
        alSourcef(source, AL_GAIN, 0.0f);
    muted = true;
}

void AudioSource::unmute() {
    muted = false;
    set_volume(volume);
}

void AudioSource::shutdown() {
    alcMakeContextCurrent(nullptr);
    if (s_context) {
        alcDestroyContext(s_context);
        s_context = nullptr;
    }
    if (s_device) {
        alcCloseDevice(s_device);
        s_device = nullptr;
    }
}
