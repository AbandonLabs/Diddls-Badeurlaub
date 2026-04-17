#ifndef DIDDL_UBOOT_H
#define DIDDL_UBOOT_H

#include "scene.h"
#include "animation.h"
#include "sprite.h"
#include "audio_source.h"
#include "mini_bubble_manager.h"

class DiddlUBoot : public Scene {

private:
    Animation    uboot_anim;
    Sprite*      uboot;

    Animation    uboot_wink_anim;
    Sprite*      uboot_wink;

    AudioSource* breathing;
    AudioSource* rowing;

    ALuint       hello_buffer;
    AudioSource* hello;

    MiniBubbleManager* mini_bubbles;

    void (*callback)();

    bool active;
    bool should_say_hello;
    bool is_saying_hello;
    double time_until_hello_sound;
    double time_until_mini_bubble;

public:
    DiddlUBoot(ALuint rowing_buffer, ALuint breathing_buffer,
               MiniBubbleManager* mini_bubbles,
               double scene_sound_volume, double click_sound_volume);
    ~DiddlUBoot() override;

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
