#ifndef DIDDL_DELPHINSCHAUKEL_H
#define DIDDL_DELPHINSCHAUKEL_H

#include "scene.h"
#include "animation.h"
#include "sprite.h"
#include "audio_source.h"

class DiddlDelphinschaukel : public Scene {

private:
    Animation    delphin_anim;
    Sprite*      delphin;

    Animation    delphin_start_cuddle_anim;
    Sprite*      delphin_start_cuddle;

    Animation    delphin_cuddle_anim;
    Sprite*      delphin_cuddle;

    AudioSource* humming;

    ALuint       cuddle_buffer;
    AudioSource* cuddle;

    void (*callback)();

    bool active;
    bool should_start_cuddling;
    bool is_starting_cuddle;
    bool is_cuddling;

public:
    DiddlDelphinschaukel(ALuint humming_buffer, double scene_sound_volume, double click_sound_volume);
    ~DiddlDelphinschaukel() override;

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
