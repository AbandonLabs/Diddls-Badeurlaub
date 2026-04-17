#ifndef SPRITE_H
#define SPRITE_H

#include "animation.h"
#include "renderable.h"

class Scene;

/* A 2D animated sprite with optional velocity.
 * Renders a single Animation and can call back a Scene when its loop ends. */
class Sprite : public Renderable {

private:
    double     x, y, z;
    double     vx, vy;
    double     anim_time;    /* current position within the animation loop (ms) */
    Animation* anim;
    bool       mirrored;
    Scene*     loop_callback_scene;

protected:
    int    get_width();
    int    get_height();
    double get_x_speed();
    double get_y_speed();
    virtual void onClick();

public:
    Sprite(Animation* anim, double x, double y,
           double vx = 0.0, double vy = 0.0,
           double anim_start_time = 0.0,
           bool mirrored = false);
    virtual ~Sprite();

    virtual void update(double millis);
    void draw();
    void click(double x, double y);

    void   set_position(double x, double y);
    double get_x() const;
    double get_y() const;
    void   set_speed(double vx, double vy);
    void   set_anim_time(double t);
    double get_anim_time() const;
    void   set_mirrored(bool mirrored);

    /* Register a scene to receive on_animation_loop_finished() when the loop ends. */
    void set_loop_callback(Scene* scene);
};

#endif
