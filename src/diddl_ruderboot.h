#ifndef DIDDL_RUDERBOOT_H
#define DIDDL_RUDERBOOT_H

#include "scene.h"
#include "animation.h"
#include "sprite.h"
#include "audio_source.h"

/* Sub-animation: the sinking boat (runs independently after separation). */
class DiddlRuderbootSinkingBoat : public Scene {

private:
    Animation sinken_anim;
    Sprite*   sinken;

    Animation fisch_anim;
    Sprite*   fisch;

    Animation fisch_nimmt_anim;
    Sprite*   fisch_nimmt;

    Animation abschleppen_anim;
    Sprite*   abschleppen;

    bool active;
    bool at_seabed;
    bool fish_active;
    bool being_towed;

public:
    DiddlRuderbootSinkingBoat();
    ~DiddlRuderbootSinkingBoat() override;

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


class DiddlRuderboot : public Scene {

private:
    Animation    ruder_anim;
    Sprite*      ruder;

    Animation    absaufen_anim;
    Sprite*      absaufen;

    Animation    rettungsring_anim;
    Sprite*      rettungsring;

    AudioSource* rowing;

    ALuint       auweia_buffer;
    AudioSource* auweia;

    ALuint       weinen_buffer;
    AudioSource* weinen;

    void (*callback)();

    bool active;
    bool should_start_sinking;
    bool is_sinking;
    bool main_interaction_done;

    DiddlRuderbootSinkingBoat sinking_boat;

public:
    DiddlRuderboot(ALuint rowing_buffer, double scene_sound_volume, double click_sound_volume);
    ~DiddlRuderboot() override;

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
