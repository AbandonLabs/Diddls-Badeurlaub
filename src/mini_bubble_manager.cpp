#include <stdlib.h>

#include "mini_bubble_manager.h"
#include "media.h"

MiniBubbleManager::MiniBubbleManager() {
    anim.load_from_files(MINIBLASE, 1000, 1);
    for (int i = 0; i < MAX_MINI_BUBBLE_GROUPS; i++)
        groups[i] = new MiniBubbleGroup(&anim);
}

MiniBubbleManager::~MiniBubbleManager() {
    cleanup();
}

void MiniBubbleManager::cleanup() {
    for (int i = 0; i < MAX_MINI_BUBBLE_GROUPS; i++) {
        delete groups[i];
        groups[i] = nullptr;
    }
}

void MiniBubbleManager::update(double millis) {
    for (int i = 0; i < MAX_MINI_BUBBLE_GROUPS; i++)
        if (groups[i])
            groups[i]->update(millis);
}

void MiniBubbleManager::draw() {
    for (int i = 0; i < MAX_MINI_BUBBLE_GROUPS; i++)
        if (groups[i])
            groups[i]->draw();
}

void MiniBubbleManager::add_bubble(double x, double y, double vx) {
    for (int i = 0; i < MAX_MINI_BUBBLE_GROUPS; i++) {
        if (groups[i] && !groups[i]->is_alive()) {
            groups[i]->start(x, y, vx, 40.0 + (rand() % 11));
            return;
        }
    }
}
