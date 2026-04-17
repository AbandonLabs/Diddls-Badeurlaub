#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <GL/gl.h>

#include "pngtexture.h"
#include "animation.h"

Animation::Animation() {
    frame_count    = 0;
    millis_per_frame = 0;
    frame_textures = nullptr;
    width  = 0;
    height = 0;
}

Animation::~Animation() {
    cleanup();
}

int Animation::load_from_files(const char* filename_prefix, int ms_per_frame, int count) {
    cleanup();

    if (!filename_prefix || filename_prefix[0] == '\0')
        return -1;
    if (count < 0)
        count = 0;
    if (count > 999)
        return -1;
    if (ms_per_frame < 5 || ms_per_frame > 1000)
        return -1;

    int prefix_len = (int)strlen(filename_prefix);
    char* filename = (char*)malloc((size_t)(prefix_len + 8));
    if (!filename)
        return -1;

    frame_textures = (GLuint*)malloc(sizeof(GLuint) * (count > 0 ? count : 1));
    if (!frame_textures) {
        free(filename);
        return -1;
    }

    frame_count    = 0;
    millis_per_frame = ms_per_frame;

    GLuint success = 0;
    do {
        if (count > 0 && frame_textures) {
            GLuint* heap = (GLuint*)realloc(frame_textures, sizeof(GLuint) * (size_t)(frame_count + 1));
            if (!heap) {
                free(frame_textures);
                frame_textures = nullptr;
                free(filename);
                frame_count = 0;
                return -1;
            }
            frame_textures = heap;
        }
        sprintf(filename, "%s%d.png", filename_prefix, frame_count);
        success = loadTextureFromPNG(filename, &width, &height);
        frame_textures[frame_count] = success;
        if (success == (GLuint)-1)
            success = 0;
        if (success)
            frame_count++;
    } while (success && (count == 0 || count > frame_count));
    free(filename);

    if (frame_count > 0 && (count == 0 || frame_count == count))
        return 0;

    free(frame_textures);
    frame_textures = nullptr;
    frame_count    = 0;
    return -1;
}

void Animation::cleanup() {
    frame_count    = 0;
    millis_per_frame = 0;
    if (frame_textures) {
        free(frame_textures);
        frame_textures = nullptr;
    }
    width  = 0;
    height = 0;
}

GLuint Animation::get_frame(int time_ms) {
    while (time_ms < 0)
        time_ms += get_loop_time();
    if (frame_count <= 0 || millis_per_frame <= 0 || millis_per_frame > 1000 || !frame_textures)
        return 0;
    int frame = (time_ms / millis_per_frame) % frame_count;
    return frame_textures[frame];
}

int Animation::get_loop_time() {
    return frame_count * millis_per_frame;
}

int Animation::get_width() {
    return width;
}

int Animation::get_height() {
    return height;
}

int Animation::get_frame_count() {
    return frame_count;
}

int Animation::get_millis_per_frame() {
    return millis_per_frame;
}

GLuint Animation::get_frame_texture(int frame) {
    if (frame >= 0 && frame < frame_count)
        return frame_textures[frame];
    return 0;
}
