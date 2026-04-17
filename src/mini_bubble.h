#ifndef MINI_BUBBLE_H
#define MINI_BUBBLE_H

#include "sprite.h"

/* A small, physics-simulated bubble that rises from the seabed or from scenes.
 * Destroyed when it reaches the water surface. */
class MiniBubble : public Sprite {

private:
    bool destroyed;

public:
    explicit MiniBubble(Animation* anim);
    ~MiniBubble() override;

    void update(double millis) override;
    void start(double x, double y, double vx, double vy);
    bool is_alive() const;

    double get_x_speed();
    double get_y_speed();
};

#endif
