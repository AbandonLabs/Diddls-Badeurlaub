#include <stdlib.h>

#include "fish_manager.h"
#include "media.h"
#include "frequencies.h"

FishManager::FishManager(double freq, double vol)
    : fish_count(0), anim_count(4), animations(nullptr),
      frequency(freq), click_volume(vol),
      time_until_change(25000.0 + (rand() % 31) * 500.0),
      muted(false)
{
    for (int i = 0; i < MAX_FISH; i++) {
        fish[i]            = nullptr;
        pending_changes[i] = NO_CHANGE;
    }

    animations = (Animation**)malloc(sizeof(Animation*) * (size_t)anim_count);
    if (!animations)
        return;
    animations[0] = new Animation(); animations[0]->load_from_files(FISCH1, 50, 14);
    animations[1] = new Animation(); animations[1]->load_from_files(FISCH2, 50, 24);
    animations[2] = new Animation(); animations[2]->load_from_files(FISCH3, 50, 24);
    animations[3] = new Animation(); animations[3]->load_from_files(FISCH4, 50, 24);

    fish_count = random_number_of_elements(frequency, false);
    if (fish_count > MAX_FISH) fish_count = MAX_FISH;

    for (int i = 0; i < fish_count; i++) {
        int    type   = rand() % anim_count;
        bool   right  = ((rand() % 2) == 1);
        double speed  = (50.0 + (rand() % 50) + (type == 0 ? 50.0 : 0.0)) * (right ? -1.0 : 1.0);
        fish[i] = new Fish(animations[type],
                           rand() % (800 + animations[type]->get_width()),
                           600.0 - (260.0 + (rand() % 180)),
                           speed, click_volume);
        if (fish[i])
            fish[i]->set_warp_callback(this, i);
    }
}

FishManager::~FishManager() {
    cleanup();
}

void FishManager::cleanup() {
    if (animations) {
        for (int i = 0; i < anim_count; i++)
            delete animations[i];
        free(animations);
        animations = nullptr;
        anim_count = 0;
    }
    for (int i = 0; i < MAX_FISH; i++) {
        delete fish[i];
        fish[i] = nullptr;
    }
    fish_count = 0;
}

Fish* FishManager::create_fish(bool at_edge) {
    int    type  = rand() % anim_count;
    bool   right = ((rand() % 2) == 1);
    double speed = (50.0 + (rand() % 50) + (type == 0 ? 50.0 : 0.0)) * (right ? -1.0 : 1.0);
    double sx = at_edge ? (right ? 800.0 : -(double)animations[type]->get_width())
                        : (double)(rand() % (800 + animations[type]->get_width()));
    return new Fish(animations[type],
                    sx, 600.0 - (260.0 + (rand() % 180)),
                    speed, click_volume);
}

void FishManager::update(double millis) {
    time_until_change -= millis;
    if (time_until_change <= 0.0) {
        time_until_change += 25000.0 + (rand() % 31) * 500.0;
        int new_count = random_number_of_elements(frequency, false);
        if (new_count <= fish_count) {
            for (int i = 0; i < new_count; i++)
                pending_changes[i] = CHANGE_FISH;
            for (int i = new_count; i < fish_count; i++)
                pending_changes[i] = REMOVE_FISH;
        } else {
            for (int i = 0; i < fish_count; i++)
                pending_changes[i] = CHANGE_FISH;
            for (int i = fish_count; i < new_count; i++) {
                fish[i] = create_fish(true);
                if (fish[i]) {
                    if (muted) fish[i]->mute();
                    fish[i]->set_warp_callback(this, i);
                }
                fish_count++;
            }
        }
    }

    for (int i = 0; i < fish_count; i++)
        if (fish[i])
            fish[i]->update(millis);
}

void FishManager::draw() {
    for (int i = 0; i < fish_count; i++)
        if (fish[i])
            fish[i]->draw();
}

void FishManager::click(double x, double y) {
    for (int i = 0; i < fish_count; i++)
        if (fish[i])
            fish[i]->click(x, y);
}

void FishManager::mute() {
    muted = true;
    for (int i = 0; i < fish_count; i++)
        if (fish[i]) fish[i]->mute();
}

void FishManager::unmute() {
    muted = false;
    for (int i = 0; i < fish_count; i++)
        if (fish[i]) fish[i]->unmute();
}

void FishManager::on_fish_warp(double millis_left, int id) {
    if (id < 0 || id >= MAX_FISH)
        return;
    if (pending_changes[id] == NO_CHANGE)
        return;

    delete fish[id];
    fish[id] = nullptr;

    if (pending_changes[id] == CHANGE_FISH) {
        fish[id] = create_fish(true);
        if (fish[id]) {
            if (muted) fish[id]->mute();
            fish[id]->set_warp_callback(this, id);
            if (millis_left > 0.0)
                fish[id]->update(millis_left);
        }
    } else if (id == fish_count - 1) {
        /* REMOVE_FISH: trim trailing nulls */
        while (fish_count > 0 && !fish[fish_count - 1])
            fish_count--;
    }

    pending_changes[id] = NO_CHANGE;
}
