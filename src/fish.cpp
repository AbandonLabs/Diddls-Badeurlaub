#include "fish.h"
#include "media.h"
#include "fish_manager.h"

static constexpr double FAST_FACTOR = 10.0;

ALuint Fish::s_click_buffer = 0;

void Fish::load_sounds() {
    s_click_buffer = AudioSource::loadBuffer(FISCH_POI);
}

Fish::Fish(Animation* animation, double sx, double sy, double speed, double vol)
    : Sprite(animation, sx, sy, speed, 0.0, 0.0, speed < 0.0),
      fast(false), play_click_sound(false),
      start_x(sx), start_y(sy),
      swim_speed(speed),
      swimming_left(speed < 0.0),
      click_volume(vol),
      click_sound(Fish::s_click_buffer),
      manager(nullptr), manager_id(0)
{
    click_sound.set_volume(vol);
}

Fish::~Fish() {}

void Fish::onClick() {
    if (!fast)
        play_click_sound = true;
    fast = true;
}

void Fish::update(double millis) {
    if (play_click_sound) {
        click_sound.play();
        play_click_sound = false;
    }

    double prev_x = get_x();
    Sprite::update(millis);

    if (fast)
        set_position(prev_x + (get_x() - prev_x) * FAST_FACTOR, get_y());

    if (!swimming_left && get_x() > 800.0) {
        if (manager) {
            double overshoot  = get_x() - 800.0;
            bool   was_fast   = fast;
            fast = false;
            set_position(-get_width(), get_y());
            manager->on_fish_warp(overshoot / (was_fast ? FAST_FACTOR : 1.0) * 1000.0 / swim_speed, manager_id);
            return;
        }
        set_position((get_x() - 800.0) / (fast ? FAST_FACTOR : 1.0) - get_width(), get_y());
        fast = false;
    } else if (swimming_left && get_x() + get_width() < 0.0) {
        if (manager) {
            double overshoot  = -(get_width() + get_x());
            bool   was_fast   = fast;
            fast = false;
            set_position(800.0, get_y());
            manager->on_fish_warp(overshoot / (was_fast ? FAST_FACTOR : 1.0) * 1000.0 / swim_speed, manager_id);
            return;
        }
        set_position((get_x() + get_width()) / (fast ? FAST_FACTOR : 1.0) + 800.0, get_y());
        fast = false;
    }
}

void Fish::mute() {
    click_sound.set_volume(0.0);
}

void Fish::unmute() {
    click_sound.set_volume(click_volume);
}

void Fish::set_warp_callback(FishManager* mgr, int id) {
    manager    = mgr;
    manager_id = id;
}
