#include <stdlib.h>

#include "mini_bubble.h"

static constexpr double WATER_SURFACE_Y = 232.0;

MiniBubble::MiniBubble(Animation* animation)
    : Sprite(animation, 0.0, 0.0, 0.0, 0.0, 0.0), destroyed(true)
{}

MiniBubble::~MiniBubble() {}

void MiniBubble::update(double millis) {
    if (destroyed)
        return;
    double old_y = get_y();
    Sprite::update(millis);
    double new_y = get_y();
    double x     = get_x();

    int steps = ((int)(new_y / 5.0)) - ((int)(old_y / 5.0));
    for (int i = 0; i < steps; i++) {
        x    += (double)(rand() % 3) - 1.0;
        new_y += ((double)(rand() % 9) - 4.0) / 4.0;
    }
    set_position(x, new_y);

    if (new_y > 600.0 - WATER_SURFACE_Y)
        destroyed = true;
}

void MiniBubble::start(double x, double y, double vx, double vy) {
    set_position(x, y);
    set_speed(vx, vy);
    destroyed = false;
}

bool MiniBubble::is_alive() const { return !destroyed; }

double MiniBubble::get_x_speed() { return Sprite::get_x_speed(); }
double MiniBubble::get_y_speed() { return Sprite::get_y_speed(); }
