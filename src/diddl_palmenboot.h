#ifndef DIDDL_PALMENBOOT_H
#define DIDDL_PALMENBOOT_H

#include "scene.h"
#include "animation.h"
#include "sprite.h"
#include "audio_source.h"

class DiddlPalmenboot : public Scene {

private:
    Animation    boot_anim;
    Sprite*      boot;

    Animation    fische_anim;
    Sprite*      fische;

    ALuint       achja_buffer;
    AudioSource* achja;

    void (*callback)();

    bool active;

public:
    DiddlPalmenboot(double scene_sound_volume, double click_sound_volume);
    ~DiddlPalmenboot() override;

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
