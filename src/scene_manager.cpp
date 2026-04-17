#include <stdlib.h>

#include "scene_manager.h"

#include "diddl_fass.h"
#include "diddl_schwan.h"
#include "diddl_ruderboot.h"
#include "diddl_delphinboot.h"
#include "diddl_delphinschaukel.h"
#include "diddl_trinkend.h"
#include "diddl_liebesboot.h"
#include "diddl_palmenboot.h"
#include "diddl_seenot.h"
#include "diddl_luftblase.h"
#include "diddl_logo.h"
#include "diddl_fahrrad.h"
#include "diddl_fisch.h"
#include "diddl_uboot.h"

#include "media.h"

SceneManager::SceneManager(MiniBubbleManager* mini_bubbles, bool* enabled_scenes,
                           double scene_vol, double click_vol) {
    for (int i = 0; i < SCENE_COUNT; i++)
        scenes[i] = nullptr;

    no_scenes = true;
    if (enabled_scenes) {
        for (int i = 0; i < SCENE_COUNT; i++) {
            if (enabled_scenes[i]) { no_scenes = false; break; }
        }
    }

    current_scene  = -1;
    scene_count    = 0;
    rowing_buffer  = 0;
    breathing_buffer = 0;
    humming_buffer = 0;

    if (no_scenes)
        return;

    rowing_buffer    = AudioSource::loadBuffer(DIDDL_RUDERN);
    breathing_buffer = AudioSource::loadBuffer(DIDDL_ATMEN);
    humming_buffer   = AudioSource::loadBuffer(DIDDL_SUMMEN);

    int j = 0;
    if (!enabled_scenes || enabled_scenes[0])  scenes[j++] = new DiddlFass(scene_vol, click_vol);
    if (!enabled_scenes || enabled_scenes[1])  scenes[j++] = new DiddlSchwan(scene_vol, click_vol);
    if (!enabled_scenes || enabled_scenes[2])  scenes[j++] = new DiddlRuderboot(rowing_buffer, scene_vol, click_vol);
    if (!enabled_scenes || enabled_scenes[3])  scenes[j++] = new DiddlDelphinboot(humming_buffer, scene_vol, click_vol);
    if (!enabled_scenes || enabled_scenes[4])  scenes[j++] = new DiddlDelphinschaukel(humming_buffer, scene_vol, click_vol);
    if (!enabled_scenes || enabled_scenes[5])  scenes[j++] = new DiddlTrinkend(scene_vol, click_vol);
    if (!enabled_scenes || enabled_scenes[6])  scenes[j++] = new DiddlLiebesboot(rowing_buffer, scene_vol, click_vol);
    if (!enabled_scenes || enabled_scenes[7])  scenes[j++] = new DiddlPalmenboot(scene_vol, click_vol);
    if (!enabled_scenes || enabled_scenes[8])  scenes[j++] = new DiddlSeenot(scene_vol, click_vol);
    if (!enabled_scenes || enabled_scenes[9])  scenes[j++] = new DiddlLuftblase(scene_vol, click_vol);
    if (!enabled_scenes || enabled_scenes[10]) scenes[j++] = new DiddlLogo(scene_vol, click_vol);
    if (!enabled_scenes || enabled_scenes[11]) scenes[j++] = new DiddlFahrrad(breathing_buffer, mini_bubbles, scene_vol, click_vol);
    if (!enabled_scenes || enabled_scenes[12]) scenes[j++] = new DiddlFisch(breathing_buffer, mini_bubbles, scene_vol, click_vol);
    if (!enabled_scenes || enabled_scenes[13]) scenes[j++] = new DiddlUBoot(rowing_buffer, breathing_buffer, mini_bubbles, scene_vol, click_vol);
    scene_count = j;

    shuffle();
}

void SceneManager::shuffle() {
    if (no_scenes)
        return;
    if (current_scene != -1)
        stop();
    /* Fisher-Yates shuffle */
    for (int i = scene_count - 1; i >= 1; i--) {
        int j = rand() % (i + 1);
        Scene* tmp = scenes[i];
        scenes[i]  = scenes[j];
        scenes[j]  = tmp;
    }
}

SceneManager::~SceneManager() {
    if (no_scenes)
        return;
    for (int i = 0; i < SCENE_COUNT; i++) {
        delete scenes[i];
        scenes[i] = nullptr;
    }
}

void SceneManager::update(double millis) {
    if (no_scenes)
        return;
    if (current_scene >= 0 && current_scene < SCENE_COUNT && scenes[current_scene])
        scenes[current_scene]->update(millis);
}

void SceneManager::draw() {
    if (no_scenes)
        return;
    if (current_scene >= 0 && current_scene < SCENE_COUNT && scenes[current_scene])
        scenes[current_scene]->draw();
}

void SceneManager::click(double x, double y) {
    if (no_scenes)
        return;
    if (current_scene >= 0 && current_scene < SCENE_COUNT && scenes[current_scene])
        scenes[current_scene]->click(x, y);
}

void SceneManager::start() {
    if (no_scenes)
        return;
    int to_stop = -1;
    bool force  = false;
    if (current_scene >= 0 && current_scene < SCENE_COUNT && scenes[current_scene]) {
        to_stop = current_scene;
        if (!scenes[current_scene]->is_active())
            force = true;
    }
    current_scene = (current_scene + 1) % scene_count;
    int to_start = scenes[current_scene] ? current_scene : -1;

    if (to_stop != to_start || force) {
        if (to_stop != -1) scenes[to_stop]->stop();
        if (to_start != -1) scenes[to_start]->start();
    }
}

void SceneManager::start_previous() {
    if (no_scenes)
        return;
    int to_stop = -1;
    bool force  = false;
    if (current_scene >= 0 && current_scene < SCENE_COUNT && scenes[current_scene]) {
        to_stop = current_scene;
        if (!scenes[current_scene]->is_active())
            force = true;
    }
    current_scene = (current_scene > 0) ? current_scene - 1 : scene_count - 1;
    int to_start  = scenes[current_scene] ? current_scene : -1;

    if (to_stop != to_start || force) {
        if (to_stop != -1) scenes[to_stop]->stop();
        if (to_start != -1) scenes[to_start]->start();
    }
}

void SceneManager::set_finished_callback(void (*cb)()) {
    if (no_scenes)
        return;
    for (int i = 0; i < SCENE_COUNT; i++)
        if (scenes[i])
            scenes[i]->set_finished_callback(cb);
}

void SceneManager::stop() {
    if (no_scenes)
        return;
    current_scene = -1;
    for (int i = 0; i < SCENE_COUNT; i++)
        if (scenes[i])
            scenes[i]->stop();
    shuffle();
}

void SceneManager::mute() {
    if (no_scenes)
        return;
    for (int i = 0; i < SCENE_COUNT; i++)
        if (scenes[i])
            scenes[i]->mute();
}

void SceneManager::unmute() {
    if (no_scenes)
        return;
    for (int i = 0; i < SCENE_COUNT; i++)
        if (scenes[i])
            scenes[i]->unmute();
}

void SceneManager::on_animation_loop_finished(double /*millis_left*/) {
    /* SceneManager itself doesn't use animation loop callbacks */
}

bool SceneManager::is_active() {
    if (no_scenes)
        return false;
    if (current_scene >= 0 && current_scene < SCENE_COUNT && scenes[current_scene])
        return scenes[current_scene]->is_active();
    return false;
}
