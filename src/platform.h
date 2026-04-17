/* platform.h — Platform portability boundary for Diddls Badeurlaub
 *
 * This header documents which parts of the code are platform-specific and
 * what would need to change to support xscreensaver or Windows.
 *
 * CURRENT PLATFORM: Linux / X11 / SDL2 / GLX
 *
 * ─────────────────────────────────────────────────────────────────────────
 * To port to xscreensaver (non-XFCE):
 *   - main.cpp: The -window-id / XSCREENSAVER_WINDOW detection already works
 *     for xscreensaver.  No changes needed for basic support.
 *   - settings.h/cpp: Replace xfconf calls with xscreensaver's -prefs XML
 *     format if per-screensaver configuration is desired.
 *   - The GLX fallback in main.cpp is already xscreensaver-compatible.
 *
 * ─────────────────────────────────────────────────────────────────────────
 * To port to Windows:
 *   - Replace GLX fallback code (glXCreateContext, glXSwapBuffers, etc.)
 *     with WGL equivalents (wglCreateContext, SwapBuffers).
 *   - Replace setenv() with SetEnvironmentVariable().
 *   - Replace getenv() with GetEnvironmentVariable() (or keep, it works).
 *   - audio_source.cpp: setenv("ALSOFT_DRIVERS", ...) is Linux-specific;
 *     remove or replace with Windows-appropriate OpenAL backend selection.
 *   - settings.h/cpp: Replace xfconf with Win32 registry or an .ini file.
 *   - SDL2 window creation in main.cpp is already cross-platform.
 *
 * ─────────────────────────────────────────────────────────────────────────
 * Platform-specific code locations:
 *   main.cpp       — GLX fallback context, X11 window detection, setenv()
 *   audio_source.cpp — setenv("ALSOFT_DRIVERS", ...) for Linux audio backend
 *   settings.cpp   — xfconf API (Linux/XFCE only)
 */

#pragma once

/* Detect embedded screensaver mode from command-line arguments and environment.
 * Sets *window_id to the host window X11 ID (0 if not embedded).
 * Returns true if running embedded. */
static inline bool detect_embedded_mode(int argc, char** argv, unsigned long* window_id) {
    *window_id = 0;
    bool embedded = false;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-root") == 0) {
            /* xscreensaver -root: standalone fullscreen — not embedded */
            break;
        }
        if (i + 1 < argc && strcmp(argv[i], "-window-id") == 0) {
            *window_id = strtoul(argv[i + 1], nullptr, 0);
            embedded   = true;
            break;
        }
    }

    const char* env = getenv("XSCREENSAVER_WINDOW");
    if (env && env[0]) {
        *window_id = strtoul(env, nullptr, 0);
        embedded   = true;
    }

    return embedded;
}
