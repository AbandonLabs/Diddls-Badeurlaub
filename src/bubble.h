#ifndef BUBBLE_H
#define BUBBLE_H

#include "sprite.h"
#include "audio_source.h"

class BubbleManager;

/* A rising air bubble.  Moves upward, wobbles randomly on the x-axis,
 * and pops with a sound when it hits the water surface or is clicked. */
class Bubble : public Sprite {

private:
    bool   popping;               /* bubble is in the pop animation */
    bool   play_pop_sound;        /* trigger pop sound on next update */
    double start_x, start_y;
    int    ms_per_frame;
    int    loop_time;
    double rise_speed;
    double pop_sound_volume;
    AudioSource pop_sound;

    static ALuint s_pop_buffer;

    BubbleManager* manager;
    int            manager_id;

protected:
    void onClick() override;

public:
    Bubble(Animation* anim, double start_x, double start_y,
           double rise_speed, double pop_sound_volume);
    ~Bubble() override;

    void update(double millis) override;
    void mute();
    void unmute();

    void set_destroyed_callback(BubbleManager* manager, int id);

    static void load_sounds();
};

#endif
