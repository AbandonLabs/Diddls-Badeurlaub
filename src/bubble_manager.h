#ifndef BUBBLE_MANAGER_H
#define BUBBLE_MANAGER_H

#include "animation.h"
#include "renderable.h"
#include "bubble.h"

static constexpr int MAX_BUBBLES = 10;

/* Manages a dynamic pool of rising bubbles. */
class BubbleManager : public Renderable {

private:
    enum ChangeAction { NO_CHANGE = 0, REMOVE_BUBBLE, CHANGE_BUBBLE };

    int        bubble_count;
    Bubble*    bubbles[MAX_BUBBLES];
    int        anim_count;
    Animation** animations;
    double     frequency;
    double     pop_volume;
    double     time_until_change;
    ChangeAction pending_changes[MAX_BUBBLES];
    bool       muted;
    void cleanup();

    Bubble* create_bubble();

public:
    BubbleManager(double frequency, double pop_volume);
    ~BubbleManager() override;

    void update(double millis) override;
    void draw()                override;
    void click(double x, double y);
    void mute();
    void unmute();

    /* Called by Bubble when it pops. Do NOT call directly. */
    void on_bubble_destroyed(double millis_left, int bubble_id);
};

#endif
