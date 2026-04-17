#include <stdlib.h>

#include "background_music.h"
#include "media.h"

BackgroundMusic::BackgroundMusic(double vol)
    : track_count(5), track_buffers(nullptr), tracks(nullptr), current_track(-1), volume(vol)
{
    track_buffers = (ALuint*)malloc(sizeof(ALuint) * (size_t)track_count);
    if (!track_buffers)
        return;
    track_buffers[0] = AudioSource::loadBuffer(MUSIC1);
    track_buffers[1] = AudioSource::loadBuffer(MUSIC2);
    track_buffers[2] = AudioSource::loadBuffer(MUSIC3);
    track_buffers[3] = AudioSource::loadBuffer(MUSIC4);
    track_buffers[4] = AudioSource::loadBuffer(MUSIC5);

    tracks = (AudioSource**)malloc(sizeof(AudioSource*) * (size_t)track_count);
    if (!tracks) {
        cleanup();
        return;
    }
    for (int i = 0; i < track_count; i++) {
        tracks[i] = new AudioSource(track_buffers[i], true);
        if (tracks[i])
            tracks[i]->set_volume(vol);
    }
}

BackgroundMusic::~BackgroundMusic() {
    cleanup();
}

void BackgroundMusic::play_random_track() {
    if (!tracks || track_count <= 0)
        return;
    int track;
    do {
        track = rand() % track_count;
    } while (track == current_track);
    stop();
    tracks[track]->play();
    current_track = track;
}

void BackgroundMusic::stop() {
    if (!tracks || track_count <= 0)
        return;
    if (current_track >= 0 && current_track < track_count)
        tracks[current_track]->stop();
    current_track = -1;
}

void BackgroundMusic::mute() {
    for (int i = 0; i < track_count; i++)
        if (tracks && tracks[i])
            tracks[i]->set_volume(0.0);
}

void BackgroundMusic::unmute() {
    for (int i = 0; i < track_count; i++)
        if (tracks && tracks[i])
            tracks[i]->set_volume(volume);
}

void BackgroundMusic::cleanup() {
    if (tracks) {
        for (int i = 0; i < track_count; i++) {
            if (tracks[i]) {
                tracks[i]->stop();
                delete tracks[i];
            }
        }
        free(tracks);
        tracks = nullptr;
    }
    if (track_buffers) {
        for (int i = 0; i < track_count; i++)
            if (track_buffers[i])
                alDeleteBuffers(1, track_buffers + i);
        free(track_buffers);
        track_buffers = nullptr;
        track_count   = 0;
    }
}
