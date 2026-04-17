#ifndef DIDDL_TRINKEND_H
#define DIDDL_TRINKEND_H

#include "scene.h"
#include "animation.h"
#include "sprite.h"
#include "audio_source.h"

class DiddlTrinkend : public Scene {

private:
    Animation    trink_anim;
    Sprite*      trink;

    Animation    trink_wink_anim;
    Sprite*      trink_wink;

    ALuint       schluerf_buffer;
    AudioSource* schluerf;

    ALuint       hello_buffer;
    AudioSource* hello;

    void (*callback)();

    bool active;
    bool should_say_hello;
    bool is_saying_hello;
    double time_until_hello_sound;

public:
    DiddlTrinkend(double scene_sound_volume, double click_sound_volume);
    ~DiddlTrinkend() override;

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
