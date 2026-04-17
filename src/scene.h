#ifndef SCENE_H
#define SCENE_H

#include "renderable.h"

/* Abstract base class for all 14 Diddl animation scenes.
 * Each concrete scene owns its sprites, audio, and state machine. */
class Scene : public Renderable {

private:
    double scene_sound_volume;
    double click_sound_volume;

protected:
    Scene();
    Scene(double scene_sound_volume, double click_sound_volume);
    double get_scene_sound_volume() const;
    double get_click_sound_volume() const;

public:
    virtual ~Scene();

    virtual void update(double millis) = 0;
    virtual void draw() = 0;
    virtual void click(double x, double y) = 0;

    virtual void start() = 0;
    virtual void stop()  = 0;
    virtual void mute()   = 0;
    virtual void unmute() = 0;

    /* Called when the scene ends naturally (not via stop()).
     * The callback is invoked from within update(). */
    virtual void set_finished_callback(void (*callback)()) = 0;

    /* Called by an owned Sprite when its animation loop completes.
     * Do NOT call from outside the scene's own Sprite objects. */
    virtual void on_animation_loop_finished(double millis_left) = 0;

    virtual bool is_active() = 0;
};

#endif
