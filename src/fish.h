#ifndef FISH_H
#define FISH_H

#include "sprite.h"
#include "audio_source.h"

class FishManager;

/* A background fish that swims across the screen and wraps around. */
class Fish : public Sprite {

private:
    bool   fast;             /* clicked → swim at FAST_FACTOR speed */
    bool   play_click_sound;
    double start_x, start_y;
    double swim_speed;       /* signed: negative = swimming left */
    bool   swimming_left;
    double click_volume;
    AudioSource click_sound;
    static ALuint s_click_buffer;

    FishManager* manager;
    int          manager_id;

protected:
    void onClick() override;

public:
    Fish(Animation* anim, double start_x, double start_y,
         double swim_speed, double click_volume);
    ~Fish() override;

    void update(double millis) override;
    void mute();
    void unmute();

    void set_warp_callback(FishManager* manager, int id);

    static void load_sounds();
};

#endif
