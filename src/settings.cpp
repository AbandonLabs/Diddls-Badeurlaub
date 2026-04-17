/* settings.cpp — xfconf storage for Diddls Badeurlaub */

#include "settings.h"

#ifdef HAVE_XFCONF

#include <xfconf/xfconf.h>
#include <glib.h>
#include <stdio.h>

/* ---- Default values ---- */
static const double DEFAULT_MASTER_VOLUME   = 0.5;
static const double DEFAULT_MUSIC_VOLUME    = 0.8;
static const double DEFAULT_BUBBLING_VOLUME = 0.4;
static const double DEFAULT_SCENE_VOLUME    = 0.7;
static const double DEFAULT_CLICK_VOLUME    = 0.8;
static const double DEFAULT_SEABED_FREQ     = 1.0;  /* 1.0 = many */
static const double DEFAULT_FISH_FREQ       = 0.2;  /* 0.2 = few  */
static const double DEFAULT_BUBBLE_FREQ     = 0.5;

/* ---- Load ---- */

void load_settings(bool   scenes[14],
                   double* master_volume,
                   double* music_volume,
                   double* bubbling_volume,
                   double* scene_sound_volume,
                   double* click_sound_volume,
                   double* seabed_frequency,
                   double* fish_frequency,
                   double* bubble_frequency)
{
    /* Apply defaults so any early-return path is safe. */
    for (int i = 0; i < 14; i++) scenes[i] = true;
    scenes[10]           = false;           /* Logo disabled by default */
    *master_volume       = DEFAULT_MASTER_VOLUME;
    *music_volume        = DEFAULT_MUSIC_VOLUME;
    *bubbling_volume     = DEFAULT_BUBBLING_VOLUME;
    *scene_sound_volume  = DEFAULT_SCENE_VOLUME;
    *click_sound_volume  = DEFAULT_CLICK_VOLUME;
    *seabed_frequency    = DEFAULT_SEABED_FREQ;
    *fish_frequency      = DEFAULT_FISH_FREQ;
    *bubble_frequency    = DEFAULT_BUBBLE_FREQ;

    GError* err = nullptr;
    if (!xfconf_init(&err)) {
        if (err) { fprintf(stderr, "diddl: xfconf: %s\n", err->message); g_error_free(err); }
        return;
    }

    XfconfChannel* ch = xfconf_channel_get(XFCONF_SAVER_CHANNEL);
    char path[128];

    /* On first run, write all defaults so xfce4-screensaver-preferences
     * shows the correct initial state. Sentinel: presence of the first scene key. */
    snprintf(path, sizeof(path), XFCONF_SAVER_PREFIX "/%s", xfconf_scene_keys[0]);
    if (!xfconf_channel_has_property(ch, path)) {
        for (int i = 0; i < 14; i++) {
            snprintf(path, sizeof(path), XFCONF_SAVER_PREFIX "/%s", xfconf_scene_keys[i]);
            xfconf_channel_set_bool(ch, path, i != 10 ? TRUE : FALSE);
        }
        xfconf_channel_set_double(ch, XFCONF_SAVER_PREFIX "/volume-master",    DEFAULT_MASTER_VOLUME);
        xfconf_channel_set_double(ch, XFCONF_SAVER_PREFIX "/volume-music",     DEFAULT_MUSIC_VOLUME);
        xfconf_channel_set_double(ch, XFCONF_SAVER_PREFIX "/volume-bubbling",  DEFAULT_BUBBLING_VOLUME);
        xfconf_channel_set_double(ch, XFCONF_SAVER_PREFIX "/volume-scenes",    DEFAULT_SCENE_VOLUME);
        xfconf_channel_set_double(ch, XFCONF_SAVER_PREFIX "/volume-clicks",    DEFAULT_CLICK_VOLUME);
        xfconf_channel_set_double(ch, XFCONF_SAVER_PREFIX "/frequency-seabed", DEFAULT_SEABED_FREQ);
        xfconf_channel_set_double(ch, XFCONF_SAVER_PREFIX "/frequency-fish",   DEFAULT_FISH_FREQ);
        xfconf_channel_set_double(ch, XFCONF_SAVER_PREFIX "/frequency-bubbles",DEFAULT_BUBBLE_FREQ);
    }

    for (int i = 0; i < 14; i++) {
        snprintf(path, sizeof(path), XFCONF_SAVER_PREFIX "/%s", xfconf_scene_keys[i]);
        scenes[i] = xfconf_channel_get_bool(ch, path, i == 10 ? FALSE : TRUE) != FALSE;
    }

#define RD(key, ptr, def) do { \
    snprintf(path, sizeof(path), XFCONF_SAVER_PREFIX "/" key); \
    *(ptr) = xfconf_channel_get_double(ch, path, (def)); \
} while (0)

    RD("volume-master",    master_volume,      DEFAULT_MASTER_VOLUME);
    RD("volume-music",     music_volume,       DEFAULT_MUSIC_VOLUME);
    RD("volume-bubbling",  bubbling_volume,    DEFAULT_BUBBLING_VOLUME);
    RD("volume-scenes",    scene_sound_volume, DEFAULT_SCENE_VOLUME);
    RD("volume-clicks",    click_sound_volume, DEFAULT_CLICK_VOLUME);
    RD("frequency-seabed", seabed_frequency,   DEFAULT_SEABED_FREQ);
    RD("frequency-fish",   fish_frequency,     DEFAULT_FISH_FREQ);
    RD("frequency-bubbles",bubble_frequency,   DEFAULT_BUBBLE_FREQ);
#undef RD

    xfconf_shutdown();
}

#endif /* HAVE_XFCONF */
