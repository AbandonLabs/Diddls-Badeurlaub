#ifndef DIDDL_SCHWAN_H
#define DIDDL_SCHWAN_H

#include "scene.h"
#include "animation.h"
#include "sprite.h"
#include "audio_source.h"

class DiddlSchwan : public Scene {

private:
    Animation    schwan_anim;
    Sprite*      schwan;

    Animation    schwan_wink_anim;
    Sprite*      schwan_wink;

    ALuint       blabla_buffer;
    AudioSource* blabla;

    ALuint       hello_buffer;
    AudioSource* hello;

    void (*callback)();

    bool active;
    bool should_say_hello;
    bool is_saying_hello;
    double time_until_hello_sound;

public:
    DiddlSchwan(double scene_sound_volume, double click_sound_volume);
    ~DiddlSchwan() override;

    void update(double millis) override;
    void draw()                override;
    void click(double x, double y) override;
    void mute()                override;
    void unmute()              override;

    void start()               override;
    void stop()                override;
    void set_finished_callback(void (*cb)()) override;
    void on_animation_loop_finished(double millis_left) override;
    bool is_active()           override;
};

#endif
