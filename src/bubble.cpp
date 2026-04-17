#include <stdlib.h>

#include "bubble.h"
#include "media.h"
#include "bubble_manager.h"

/* y-coordinate (in scene space, measured upward from bottom) where bubbles pop */
static constexpr double WATER_SURFACE_Y = 180.0;

ALuint Bubble::s_pop_buffer = 0;

void Bubble::load_sounds() {
    s_pop_buffer = AudioSource::loadBuffer(LUFTBLASE_BLOP);
}

Bubble::Bubble(Animation* animation, double sx, double sy, double speed, double vol)
    : Sprite(animation, sx, sy, 0.0, speed, 0.0),
      popping(false), play_pop_sound(false),
      start_x(sx), start_y(sy),
      ms_per_frame(animation ? animation->get_millis_per_frame() : 0),
      loop_time(animation ? animation->get_loop_time() : 0),
      rise_speed(speed),
      pop_sound_volume(vol),
      pop_sound(Bubble::s_pop_buffer),
      manager(nullptr), manager_id(0)
{
    pop_sound.set_volume(vol);
}

Bubble::~Bubble() {}

void Bubble::onClick() {
    if (!popping)
        play_pop_sound = true;
    popping = true;
}

void Bubble::update(double millis) {
    double x   = get_x() + get_x_speed() * millis / 1000.0;
    double y   = get_y();
    double dy  = get_y_speed() * millis / 1000.0;
    double leftover = 0.0;

    if (y + dy > 600.0 - WATER_SURFACE_Y) {
        popping = true;
        if (y < 600.0 - WATER_SURFACE_Y) {
            leftover = (y + dy - (600.0 - WATER_SURFACE_Y)) / get_y_speed() * 1000.0;
            millis  -= leftover;
            dy       = 600.0 - WATER_SURFACE_Y - y;
        }
    }

    /* Wobble: add -1/0/+1 each time the y-position crosses a 5px boundary */
    int steps = ((int)((y + dy) / 5.0)) - ((int)(y / 5.0));
    for (int i = 0; i < steps; i++)
        x += (double)(rand() % 3) - 1.0;

    y += dy;

    double t = get_anim_time();
    if (!popping) {
        if (t + millis > ms_per_frame * 8.9)
            t = ms_per_frame * 8.9;
        else
            t += millis;
    } else {
        t += 5.0 * millis;

        if (play_pop_sound && t > ms_per_frame * 8.9) {
            pop_sound.play();
            play_pop_sound = false;
        }

        if (t >= loop_time) {
            double rest = (t - loop_time) / 5.0;
            popping = false;
            set_anim_time(0.0);
            set_position(start_x, start_y);
            if (manager) {
                manager->on_bubble_destroyed(rest, manager_id);
                return;
            }
            update(rest);
            return;
        }
    }

    set_position(x, y);
    set_anim_time(t);

    if (leftover > 0.0)
        update(leftover);
}

void Bubble::mute() {
    pop_sound.set_volume(0.0);
}

void Bubble::unmute() {
    pop_sound.set_volume(pop_sound_volume);
}

void Bubble::set_destroyed_callback(BubbleManager* mgr, int id) {
    manager    = mgr;
    manager_id = id;
}
