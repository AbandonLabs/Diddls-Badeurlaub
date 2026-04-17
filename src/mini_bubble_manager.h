#ifndef MINI_BUBBLE_MANAGER_H
#define MINI_BUBBLE_MANAGER_H

#include "animation.h"
#include "renderable.h"
#include "mini_bubble_group.h"

static constexpr int MAX_MINI_BUBBLE_GROUPS = 10;

/* Manages a pool of MiniBubbleGroup objects and hands them out on request. */
class MiniBubbleManager : public Renderable {

private:
    MiniBubbleGroup* groups[MAX_MINI_BUBBLE_GROUPS];
    Animation        anim;
    void cleanup();

public:
    MiniBubbleManager();
    ~MiniBubbleManager() override;

    void update(double millis) override;
    void draw()                override;

    /* Spawn a new bubble group at (x, y) with horizontal drift vx. */
    void add_bubble(double x, double y, double vx);
};

#endif
