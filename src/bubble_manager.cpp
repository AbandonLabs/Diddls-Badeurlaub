#include <stdlib.h>

#include "bubble_manager.h"
#include "media.h"
#include "frequencies.h"

BubbleManager::BubbleManager(double freq, double vol)
    : bubble_count(0), anim_count(2), animations(nullptr),
      frequency(freq), pop_volume(vol),
      time_until_change(25000.0 + (rand() % 31) * 500.0),
      muted(false)
{
    for (int i = 0; i < MAX_BUBBLES; i++) {
        bubbles[i]         = nullptr;
        pending_changes[i] = NO_CHANGE;
    }

    animations = (Animation**)malloc(sizeof(Animation*) * (size_t)anim_count);
    if (!animations)
        return;
    animations[0] = new Animation(); animations[0]->load_from_files(LUFTBLASE, 500, 18);
    animations[1] = new Animation(); animations[1]->load_from_files(HERZBLASE, 500, 19);

    bubble_count = random_number_of_elements(frequency, true);
    if (bubble_count > MAX_BUBBLES) bubble_count = MAX_BUBBLES;

    for (int i = 0; i < bubble_count; i++) {
        bubbles[i] = create_bubble();
        if (bubbles[i])
            bubbles[i]->set_destroyed_callback(this, i);
    }
}

BubbleManager::~BubbleManager() {
    cleanup();
}

void BubbleManager::cleanup() {
    if (animations) {
        for (int i = 0; i < anim_count; i++)
            delete animations[i];
        free(animations);
        animations = nullptr;
        anim_count = 0;
    }
    for (int i = 0; i < bubble_count; i++) {
        delete bubbles[i];
        bubbles[i] = nullptr;
    }
    bubble_count = 0;
}

Bubble* BubbleManager::create_bubble() {
    int type = rand() % anim_count;
    return new Bubble(animations[type],
                      -50 + rand() % 800,
                      600 - (450 + rand() % 50),
                      25 + rand() % 35,
                      pop_volume);
}

void BubbleManager::update(double millis) {
    time_until_change -= millis;
    if (time_until_change <= 0.0) {
        time_until_change += 25000.0 + (rand() % 31) * 500.0;
        int new_count = random_number_of_elements(frequency, true);
        if (new_count <= bubble_count) {
            for (int i = 0; i < new_count; i++)
                pending_changes[i] = CHANGE_BUBBLE;
            for (int i = new_count; i < bubble_count; i++)
                pending_changes[i] = REMOVE_BUBBLE;
        } else {
            for (int i = 0; i < bubble_count; i++)
                pending_changes[i] = CHANGE_BUBBLE;
            for (int i = bubble_count; i < new_count; i++) {
                bubbles[i] = create_bubble();
                if (bubbles[i]) {
                    if (muted) bubbles[i]->mute();
                    bubbles[i]->set_destroyed_callback(this, i);
                }
                bubble_count++;
            }
        }
    }

    for (int i = 0; i < bubble_count; i++)
        if (bubbles[i])
            bubbles[i]->update(millis);
}

void BubbleManager::draw() {
    for (int i = 0; i < bubble_count; i++)
        if (bubbles[i])
            bubbles[i]->draw();
}

void BubbleManager::click(double x, double y) {
    for (int i = 0; i < bubble_count; i++)
        if (bubbles[i])
            bubbles[i]->click(x, y);
}

void BubbleManager::mute() {
    muted = true;
    for (int i = 0; i < bubble_count; i++)
        if (bubbles[i]) bubbles[i]->mute();
}

void BubbleManager::unmute() {
    muted = false;
    for (int i = 0; i < bubble_count; i++)
        if (bubbles[i]) bubbles[i]->unmute();
}

void BubbleManager::on_bubble_destroyed(double millis_left, int id) {
    if (id < 0 || id >= MAX_BUBBLES)
        return;
    if (pending_changes[id] == NO_CHANGE)
        return;

    delete bubbles[id];
    bubbles[id] = nullptr;

    if (pending_changes[id] == CHANGE_BUBBLE) {
        bubbles[id] = create_bubble();
        if (bubbles[id]) {
            if (muted) bubbles[id]->mute();
            bubbles[id]->set_destroyed_callback(this, id);
            if (millis_left > 0.0)
                bubbles[id]->update(millis_left);
        }
    } else if (id == bubble_count - 1) {
        while (bubble_count > 0 && !bubbles[bubble_count - 1])
            bubble_count--;
    }

    pending_changes[id] = NO_CHANGE;
}
