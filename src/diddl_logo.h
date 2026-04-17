#ifndef DIDDL_LOGO_H
#define DIDDL_LOGO_H

#include "scene.h"
#include "animation.h"
#include "sprite.h"
#include "audio_source.h"

class DiddlLogo : public Scene {

private:
    Animation    logo_anim;
    Sprite*      logo;

    ALuint       tusch_buffer;
    AudioSource* tusch;

    void (*callback)();

    bool active;

public:
    DiddlLogo(double scene_sound_volume, double click_sound_volume);
    ~DiddlLogo() override;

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
