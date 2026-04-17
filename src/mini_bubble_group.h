#ifndef MINI_BUBBLE_GROUP_H
#define MINI_BUBBLE_GROUP_H

#include "renderable.h"
#include "mini_bubble.h"

static constexpr int MAX_MINI_BUBBLES = 4;
static constexpr int MIN_MINI_BUBBLES = 2;

/* A cluster of 2–4 mini-bubbles rising together from one point. */
class MiniBubbleGroup : public Renderable {

private:
    bool       destroyed;
    int        bubble_count;
    MiniBubble* bubbles[MAX_MINI_BUBBLES];

public:
    explicit MiniBubbleGroup(Animation* anim);
    ~MiniBubbleGroup() override;

    void update(double millis) override;
    void draw()                override;
    void start(double x, double y, double vx, double vy);
    bool is_alive() const;
};

#endif
