#ifndef DIDDL_FISCH_H
#define DIDDL_FISCH_H

#include "scene.h"
#include "animation.h"
#include "sprite.h"
#include "audio_source.h"
#include "mini_bubble_manager.h"

class DiddlFisch : public Scene {

private:
    Animation    fisch_anim;
    Sprite*      fisch;

    AudioSource* breathing;

    ALuint       jippie_buffer;
    AudioSource* jippie;

    MiniBubbleManager* mini_bubbles;

    void (*callback)();

    bool active;
    bool got_speed_up;
    double time_until_mini_bubble;

public:
    DiddlFisch(ALuint breathing_buffer, MiniBubbleManager* mini_bubbles,
               double scene_sound_volume, double click_sound_volume);
    ~DiddlFisch() override;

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
