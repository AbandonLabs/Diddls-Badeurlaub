#ifndef DIDDL_DELPHINBOOT_H
#define DIDDL_DELPHINBOOT_H

#include "scene.h"
#include "animation.h"
#include "sprite.h"
#include "audio_source.h"

/* Sub-animation: the dolphin after it breaks free. */
class DiddlDelphinbootDolphin : public Scene {

private:
    Animation    seilreisst_anim;
    Sprite*      seilreisst;

    Animation    delphin_anim;
    Sprite*      delphin;

    ALuint       delphin_call_buffer;
    AudioSource* delphin_call;

    bool active;
    bool without_rope;

public:
    DiddlDelphinbootDolphin(double scene_sound_volume, double click_sound_volume);
    ~DiddlDelphinbootDolphin() override;

    void update(double millis) override;
    void draw()                override;
    void click(double x, double y) override;
    void start()               override;
    void start(double start_x);
    void stop()                override;
    void mute()                override;
    void unmute()              override;
    void set_finished_callback(void (*cb)()) override;
    void on_animation_loop_finished(double millis_left) override;
    bool is_active()           override;
};


class DiddlDelphinboot : public Scene {

private:
    Animation    delphin_anim;
    Sprite*      delphin;

    Animation    seilreisst_anim;
    Sprite*      seilreisst;
    double       seilreisst_x_speed;

    Animation    fischekommen_anim;
    Sprite*      fischekommen;

    Animation    fischboot_anim;
    Sprite*      fischboot;

    AudioSource* humming;

    ALuint       doing_buffer;
    AudioSource* doing;

    ALuint       auweia_buffer;
    AudioSource* auweia;

    ALuint       upsala_buffer;
    AudioSource* upsala;

    ALuint       eieiei_buffer;
    AudioSource* eieiei;

    void (*callback)();

    bool active;
    bool rope_should_rip;
    bool rope_ripping;
    double wait_for_fish;
    bool fish_appearing;
    bool main_interaction_done;

    DiddlDelphinbootDolphin dolphin_escape;

public:
    DiddlDelphinboot(ALuint humming_buffer, double scene_sound_volume, double click_sound_volume);
    ~DiddlDelphinboot() override;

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
