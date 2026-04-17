/* settings.h — xfconf-based settings for Diddls Badeurlaub
 *
 * All properties live in the "xfce4-screensaver" channel under
 * /screensavers/diddls-badeurlaub/.  This integrates with
 * xfce4-screensaver-preferences and xfconf-editor.
 *
 * Settings are configured via the XFCE screensaver settings UI.
 * The --settings command line argument is not supported.
 */
#pragma once

#define XFCONF_SAVER_CHANNEL  "xfce4-screensaver"
#define XFCONF_SAVER_PREFIX   "/screensavers/diddls-badeurlaub"

/* xfconf property names for the 14 scenes (same order as SceneManager). */
static const char* const xfconf_scene_keys[14] = {
    "scene-fass", "scene-schwan", "scene-ruderboot", "scene-delphinboot",
    "scene-delphinschaukel", "scene-karibik", "scene-diddlina", "scene-palmenboot",
    "scene-seenot", "scene-luftblase", "scene-logo", "scene-fahrrad",
    "scene-fisch", "scene-uboot"
};

#ifdef HAVE_XFCONF
/* Load all settings from xfconf.  Missing keys receive default values. */
void load_settings(bool   scenes[14],
                   double* master_volume,
                   double* music_volume,
                   double* bubbling_volume,
                   double* scene_sound_volume,
                   double* click_sound_volume,
                   double* seabed_frequency,
                   double* fish_frequency,
                   double* bubble_frequency);
#endif
