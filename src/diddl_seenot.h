#ifndef DIDDL_SEENOT_H
#define DIDDL_SEENOT_H

#include "scene.h"
#include "animation.h"
#include "sprite.h"
#include "audio_source.h"

class DiddlSeenot;

/* Adapter: forwards on_animation_loop_finished to DiddlSeenot::on_fish_loop_finished.
 * This lets DiddlSeenot distinguish fish callbacks from main-animation callbacks. */
class DiddlSeenotFishCallback : public Scene {

private:
    DiddlSeenot* seenot;

public:
    DiddlSeenotFishCallback();
    ~DiddlSeenotFishCallback() override;

    void update(double millis) override;
    void draw()                override;
    void click(double x, double y) override;
    void start()               override;
    void stop()                override;
    void mute()                override;
    void unmute()              override;
    void set_finished_callback(void (*cb)()) override;
    void on_animation_loop_finished(double millis_left) override;
    void set_seenot(DiddlSeenot* s);
    bool is_active()           override;
};


class DiddlSeenot : public Scene {

private:
    Animation    seenot1_anim;
    Sprite*      seenot1;

    Animation    seenot2_anim;
    Sprite*      seenot2;

    Animation    seenot3_anim;
    Sprite*      seenot3;

    Animation    fisch1_anim;
    Sprite*      fisch1;

    Animation    fisch2_anim;
    Sprite*      fisch2;

    Animation    fisch3_anim;
    Sprite*      fisch3;

    ALuint       wind_buffer;
    AudioSource* wind;

    ALuint       aua_buffer;
    AudioSource* aua;

    void (*callback)();

    bool active;
    bool should_start_biting;
    bool is_biting;
    bool is_screaming;
    bool main_interaction_done;
    bool fish_interaction_done;

    DiddlSeenotFishCallback fish_callback;

    bool update_seenot(double millis);   /* returns true when finished */
    void update_fish(double millis);

public:
    DiddlSeenot(double scene_sound_volume, double click_sound_volume);
    ~DiddlSeenot() override;

    void update(double millis) override;
    void draw()                override;
    void click(double x, double y) override;
    void start()               override;
    void stop()                override;
    void mute()                override;
    void unmute()              override;

    void set_finished_callback(void (*cb)()) override;
    void on_animation_loop_finished(double millis_left) override;
    void on_fish_loop_finished(double millis_left);
    bool is_active()           override;
};

#endif
