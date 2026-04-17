#ifndef ANIMATION_H
#define ANIMATION_H

#include <GL/gl.h>

class Animation {
private:
    int frame_count;
    int millis_per_frame;
    GLuint* frame_textures;
    int width;
    int height;
    void cleanup();

protected:
    int get_frame_count();
    GLuint get_frame_texture(int frame);

public:
    Animation();
    ~Animation();

    /* Load sprite frames from the media archive.
     * filename_prefix: path prefix (e.g. "media/WASSER/WASSER_")
     * millis_per_frame: display time per frame in milliseconds
     * frame_count: number of frames (0 = auto-detect)
     * Returns 0 on success, -1 on failure. */
    int load_from_files(const char* filename_prefix, int millis_per_frame, int frame_count = 0);

    /* Get the OpenGL texture for the given time position (ms, must be in [0, loop_time)). */
    GLuint get_frame(int time_ms);

    int get_loop_time();
    int get_millis_per_frame();
    int get_width();
    int get_height();
};

#endif
