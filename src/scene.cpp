#include "scene.h"

Scene::Scene() : scene_sound_volume(1.0), click_sound_volume(1.0) {}

Scene::Scene(double scene_vol, double click_vol)
    : scene_sound_volume(scene_vol), click_sound_volume(click_vol) {}

Scene::~Scene() {}

double Scene::get_scene_sound_volume() const { return scene_sound_volume; }
double Scene::get_click_sound_volume() const  { return click_sound_volume; }
