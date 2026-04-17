#ifndef DIDDL_LIEBESBOOT_H
#define DIDDL_LIEBESBOOT_H

#include "scene.h"
#include "animation.h"
#include "sprite.h"
#include "audio_source.h"

class DiddlLiebesboot : public Scene {

private:
    Animation    boot_anim;
    Sprite*      boot;

    Animation    herz_anim;
    Sprite*      herz;

    AudioSource* rowing;

    ALuint       achja_buffer;
    AudioSource* achja;

    void (*callback)();

    bool active;
    bool heart_active;

public:
    DiddlLiebesboot(ALuint rowing_buffer, double scene_sound_volume, double click_sound_volume);
    ~DiddlLiebesboot() override;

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
