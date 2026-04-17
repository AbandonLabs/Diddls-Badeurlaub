#ifndef FISH_MANAGER_H
#define FISH_MANAGER_H

#include "animation.h"
#include "renderable.h"
#include "fish.h"

static constexpr int MAX_FISH = 10;

/* Manages a dynamic pool of background fish. */
class FishManager : public Renderable {

private:
    enum ChangeAction { NO_CHANGE = 0, REMOVE_FISH, CHANGE_FISH };

    int        fish_count;
    Fish*      fish[MAX_FISH];
    int        anim_count;
    Animation** animations;
    double     frequency;
    double     click_volume;
    double     time_until_change;
    ChangeAction pending_changes[MAX_FISH];
    bool       muted;
    void cleanup();

    Fish* create_fish(bool at_edge = false);

public:
    FishManager(double frequency, double click_volume);
    ~FishManager() override;

    void update(double millis) override;
    void draw()                override;
    void click(double x, double y);
    void mute();
    void unmute();

    /* Called by Fish when it swims off screen. Do NOT call directly. */
    void on_fish_warp(double millis_left, int fish_id);
};

#endif
