#include <stdlib.h>

#include "mini_bubble_group.h"

MiniBubbleGroup::MiniBubbleGroup(Animation* animation) : destroyed(true), bubble_count(0) {
    for (int i = 0; i < MAX_MINI_BUBBLES; i++)
        bubbles[i] = new MiniBubble(animation);
}

MiniBubbleGroup::~MiniBubbleGroup() {
    for (int i = 0; i < MAX_MINI_BUBBLES; i++)
        delete bubbles[i];
}

void MiniBubbleGroup::update(double millis) {
    if (destroyed)
        return;
    bool any_alive = false;
    for (int i = 0; i < bubble_count; i++) {
        if (!bubbles[i]->is_alive())
            continue;

        /* Apply air resistance: reduce horizontal speed toward zero */
        double vx = bubbles[i]->get_x_speed();
        if (vx > 0.0) {
            vx -= millis / 150.0;
            if (vx < 0.0) vx = 0.0;
        } else if (vx < 0.0) {
            vx += millis / 150.0;
            if (vx > 0.0) vx = 0.0;
        }
        bubbles[i]->set_speed(vx, bubbles[i]->get_y_speed());

        bubbles[i]->update(millis);
        if (bubbles[i]->is_alive())
            any_alive = true;
    }
    destroyed = !any_alive;
}

void MiniBubbleGroup::draw() {
    if (destroyed)
        return;
    for (int i = 0; i < bubble_count; i++)
        if (bubbles[i]->is_alive())
            bubbles[i]->draw();
}

void MiniBubbleGroup::start(double x, double y, double vx, double vy) {
    bubble_count = MIN_MINI_BUBBLES + rand() % (MAX_MINI_BUBBLES - MIN_MINI_BUBBLES + 1);
    for (int i = 0; i < bubble_count; i++)
        bubbles[i]->start(x + (rand() % 9) - 4, y + (rand() % 9) - 4, vx, vy);
    destroyed = false;
}

bool MiniBubbleGroup::is_alive() const { return !destroyed; }
