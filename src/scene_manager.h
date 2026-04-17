#ifndef SCENE_MANAGER_H
#define SCENE_MANAGER_H

#include <AL/al.h>

#include "scene.h"
#include "mini_bubble_manager.h"

static constexpr int SCENE_COUNT = 14;

/* Owns and cycles through all animation scenes in random shuffled order. */
class SceneManager : public Scene {

private:
    Scene* scenes[SCENE_COUNT];
    int    scene_count;    /* number of enabled scenes */
    int    current_scene;
    ALuint rowing_buffer;
    ALuint breathing_buffer;
    ALuint humming_buffer;
    bool   no_scenes;      /* true when every scene is disabled */
    void shuffle();

public:
    SceneManager(MiniBubbleManager* mini_bubbles, bool* enabled_scenes,
                 double scene_sound_volume, double click_sound_volume);
    ~SceneManager() override;

    void update(double millis) override;
    void draw()                override;
    void click(double x, double y) override;
    void start()               override;
    void start_previous();
    void stop()                override;
    void mute()                override;
    void unmute()              override;

    void set_finished_callback(void (*callback)()) override;
    void on_animation_loop_finished(double millis_left) override;
    bool is_active() override;
};

#endif
