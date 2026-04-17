#include <stdlib.h>

#include "seabed_manager.h"
#include "media.h"

/* Minimum frequency value at which each seabed object is visible.
 * Objects are ordered by depth layer (z=20, z=10, z=0). */
const double SeabedManager::min_frequency[SEABED_OBJECT_COUNT] = {
    /* z=20 [0..7] */
    0.0, 0.7, 0.7, 0.7, 0.4, 0.0, 0.0, 0.4,
    /* z=10 [8..19] */
    0.7, 0.0, 0.7, 0.4, 0.0, 0.0, 0.7, 0.0, 0.7, 0.7, 0.4, 0.4,
    /* z=0  [20..31] */
    0.0, 0.4, 0.0, 0.4, 0.7, 0.0, 0.4, 0.4, 0.7, 0.0, 0.0, 0.4
};

SeabedManager::SeabedManager(double freq) : frequency(freq < 0.0 ? 0.0 : freq), anim_count(9) {
    for (int i = 0; i < SEABED_OBJECT_COUNT; i++)
        objects[i] = nullptr;

    animations = (Animation**)malloc(sizeof(Animation*) * (size_t)anim_count);
    if (!animations)
        return;

    animations[0] = new Animation(); animations[0]->load_from_files(ALGE1,  200, 16);
    animations[1] = new Animation(); animations[1]->load_from_files(ALGE2,  200, 16);
    animations[2] = new Animation(); animations[2]->load_from_files(ALGE3,  200, 16);
    animations[3] = new Animation(); animations[3]->load_from_files(STEIN1, 1000, 1);
    animations[4] = new Animation(); animations[4]->load_from_files(STEIN2, 1000, 1);
    animations[5] = new Animation(); animations[5]->load_from_files(STEIN3, 1000, 1);
    animations[6] = new Animation(); animations[6]->load_from_files(STEIN4, 1000, 1);
    animations[7] = new Animation(); animations[7]->load_from_files(STEIN5, 1000, 1);
    animations[8] = new Animation(); animations[8]->load_from_files(STEIN6, 1000, 1);

    /* z=20 depth layer */
    objects[0]  = new Sprite(animations[3], 28,  600-525);
    objects[1]  = new Sprite(animations[1], 127, 600-488, 0, 0, -400);
    objects[2]  = new Sprite(animations[8], 177, 600-532);
    objects[3]  = new Sprite(animations[4], 299, 600-541);
    objects[4]  = new Sprite(animations[0], 532, 600-496);
    objects[5]  = new Sprite(animations[2], 537, 600-495, 0, 0, -800);
    objects[6]  = new Sprite(animations[6], 552, 600-527);
    objects[7]  = new Sprite(animations[5], 679, 600-525);
    /* z=10 depth layer */
    objects[8]  = new Sprite(animations[1], 18,  600-502, 0, 0, -400);
    objects[9]  = new Sprite(animations[2], 22,  600-504, 0, 0, -800);
    objects[10] = new Sprite(animations[0], 101, 600-508);
    objects[11] = new Sprite(animations[4], 125, 600-540);
    objects[12] = new Sprite(animations[0], 168, 600-503);
    objects[13] = new Sprite(animations[5], 210, 600-527);
    objects[14] = new Sprite(animations[0], 333, 600-493);
    objects[15] = new Sprite(animations[0], 342, 600-506);
    objects[16] = new Sprite(animations[1], 465, 600-509, 0, 0, -400);
    objects[17] = new Sprite(animations[7], 491, 600-538);
    objects[18] = new Sprite(animations[0], 612, 600-502);
    objects[19] = new Sprite(animations[2], 683, 600-507, 0, 0, -800);
    /* z=0 depth layer */
    objects[20] = new Sprite(animations[4], 0,   600-566);
    objects[21] = new Sprite(animations[6], 65,  600-553);
    objects[22] = new Sprite(animations[4], 174, 600-554);
    objects[23] = new Sprite(animations[2], 227, 600-517, 0, 0, -800);
    objects[24] = new Sprite(animations[7], 330, 600-539);
    objects[25] = new Sprite(animations[3], 408, 600-543);
    objects[26] = new Sprite(animations[4], 489, 600-563);
    objects[27] = new Sprite(animations[4], 536, 600-552);
    objects[28] = new Sprite(animations[4], 624, 600-553);
    objects[29] = new Sprite(animations[7], 662, 600-553);
    objects[30] = new Sprite(animations[0], 724, 600-521);
    objects[31] = new Sprite(animations[4], 761, 600-578);
}

SeabedManager::~SeabedManager() {
    cleanup();
}

void SeabedManager::cleanup() {
    if (animations) {
        for (int i = 0; i < anim_count; i++)
            delete animations[i];
        free(animations);
        animations = nullptr;
        anim_count = 0;
    }
    for (int i = 0; i < SEABED_OBJECT_COUNT; i++) {
        delete objects[i];
        objects[i] = nullptr;
    }
}

void SeabedManager::update(double millis) {
    for (int i = 0; i < SEABED_OBJECT_COUNT; i++)
        if (objects[i])
            objects[i]->update(millis);
}

void SeabedManager::draw() {
    for (int i = 0; i < SEABED_OBJECT_COUNT; i++)
        if (objects[i] && min_frequency[i] <= frequency)
            objects[i]->draw();
}
