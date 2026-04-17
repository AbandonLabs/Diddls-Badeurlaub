#ifndef DIDDL_LUFTBLASE_H
#define DIDDL_LUFTBLASE_H

#include "scene.h"
#include "animation.h"
#include "sprite.h"
#include "audio_source.h"

class DiddlLuftblase : public Scene {

private:
    Animation    blase_anim;
    Sprite*      blase;

    ALuint       jippie_buffer;
    AudioSource* jippie;

    void (*callback)();

    bool active;
    bool got_speed_up;
    bool moving_up;
    bool left_to_right;

public:
    DiddlLuftblase(double scene_sound_volume, double click_sound_volume);
    ~DiddlLuftblase() override;

    void update(double millis) override;
    void draw()                override;
    void click(double x, double y) override;
    void start()               override;
    void stop()                override;
    void mute()                override;
    void unmute()              override;

    void set_finished_callback(void (*cb)()) override;
    void on_animation_loop_finished(double millis_left) override;
    bool is_active()           override;
};

#endif
