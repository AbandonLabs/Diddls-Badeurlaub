#ifndef DIDDL_FAHRRAD_H
#define DIDDL_FAHRRAD_H

#include "scene.h"
#include "animation.h"
#include "sprite.h"
#include "audio_source.h"
#include "mini_bubble_manager.h"

class DiddlFahrrad : public Scene {

private:
    Animation    ride_anim;
    Sprite*      ride;

    Animation    turn_anim;
    Sprite*      turn;

    AudioSource* breathing;

    ALuint       squeak_buffer;
    AudioSource* squeak;

    ALuint       turn_sound_buffer;
    AudioSource* turn_sound;

    MiniBubbleManager* mini_bubbles;

    void (*callback)();

    bool active;
    bool turning;
    bool left_to_right;
    double time_until_mini_bubble;

public:
    DiddlFahrrad(ALuint breathing_buffer, MiniBubbleManager* mini_bubbles,
                 double scene_sound_volume, double click_sound_volume);
    ~DiddlFahrrad() override;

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
