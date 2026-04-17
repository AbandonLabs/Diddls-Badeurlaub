#include <SDL2/SDL.h>
#include <SDL2/SDL_syswm.h>
#include <GL/gl.h>
#include <GL/glx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <png.h>

#include "tarloader.h"
#include "pngtexture.h"
#include "settings.h"
#include "audio_source.h"
#include "background_music.h"
#include "animation.h"
#include "sprite.h"
#include "seabed_manager.h"
#include "bubble_manager.h"
#include "mini_bubble_manager.h"
#include "fish_manager.h"
#include "scene_manager.h"
#include "media.h"
#include "platform.h"

#define MUSIC_INTERVAL_MS  (3.0 * 60.0 * 1000.0)   /* switch background track every 3 minutes */

/* ---- Global render / game state ---- */
static GLuint           background        = 0;
static GLuint           mouse_tex         = 0;
static Animation        water_animation;

static GLuint           splash_screen     = 0;
static Sprite*          water_surface     = nullptr;
static SeabedManager*   seabed            = nullptr;
static FishManager*     fish_manager      = nullptr;
static MiniBubbleManager* mini_bubble_manager = nullptr;
static BubbleManager*   bubble_manager    = nullptr;
static BackgroundMusic* background_music  = nullptr;
static SceneManager*    scene_manager     = nullptr;
static AudioSource*     bubbling_sound    = nullptr;

static int    win_width  = 800;
static int    win_height = 600;
static double gl_width   = 800.0;
static double gl_height  = 600.0;

static bool   show_mouse          = false;
static double mouse_x             = 0.0;
static double mouse_y             = 0.0;
static double music_timer         = 0.0;
static bool   fullscreen          = false; /* when launched manually; when launched by system, it always runs in embedded mode */
static bool   muted               = false;
static double time_until_mini_bubble = 0.0;

static bool embedded_mode         = false;  /* true when running inside a screensaver host */

/* GLX direct context — used in embedded mode when SDL_GL_CreateContext fails
 * because the host window was not created with an OpenGL visual by SDL.
 * Platform note: this block is Linux/X11 specific. See platform.h for porting. */
static Display*   g_glx_dpy          = nullptr;
static GLXContext  g_glx_ctx          = nullptr;
static Window      g_glx_win          = 0;
static bool        g_glx_doublebuffer = false;

/* ---- Helpers ---- */

static void advance_scene() {
    scene_manager->start();
}

static void process_click(double x, double y) {
    if (x < 0.0 || x >= 800.0 || y < 0.0 || y >= 600.0)
        return;
    if (bubble_manager) bubble_manager->click(x, y);
    if (fish_manager)   fish_manager->click(x, y);
    if (scene_manager)  scene_manager->click(x, y);
}

static void update_mouse_coords(int px, int py) {
    show_mouse = true;
    mouse_x = (double)px / win_width  * gl_width  - (gl_width  - 800.0) / 2.0;
    mouse_y = gl_height - (double)py  / win_height * gl_height - (gl_height - 600.0) / 2.0;
}

static void toggle_mute() {
    if (muted) {
        scene_manager->unmute();
        bubbling_sound->unmute();
        bubble_manager->unmute();
        fish_manager->unmute();
        background_music->unmute();
        muted = false;
    } else {
        scene_manager->mute();
        bubbling_sound->mute();
        bubble_manager->mute();
        fish_manager->mute();
        background_music->mute();
        muted = true;
    }
}

/* ---- OpenGL ---- */

static void swap_buffers(SDL_Window* win) {
    if (g_glx_ctx) {
        if (g_glx_doublebuffer)
            glXSwapBuffers(g_glx_dpy, g_glx_win);
        else
            glFlush();
    } else {
        SDL_GL_SwapWindow(win);
    }
}

static void handle_resize(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    double aspect = (double)w / (double)h;
    double gw, gh;
    if (aspect > 4.0 / 3.0) {
        gw = 600.0 * aspect;
        gh = 600.0;
    } else {
        gw = 800.0;
        gh = 800.0 * (double)h / (double)w;
    }
    glOrtho((800.0 - gw) / 2.0, 800.0 + (gw - 800.0) / 2.0,
            (600.0 - gh) / 2.0, 600.0 + (gh - 600.0) / 2.0,
            0, 128);
    gl_width   = gw;
    gl_height  = gh;
    win_width  = w;
    win_height = h;
}

static void init_gl() {
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glEnable(GL_TEXTURE_2D);
}

static void draw_black_borders() {
    double xb = (gl_width  - 800.0) + 1.0;
    double yb = (gl_height - 600.0) + 1.0;
    if (xb < 0.0) xb = 0.0;
    if (yb < 0.0) yb = 0.0;

    glBindTexture(GL_TEXTURE_2D, 0);
    glColor3f(0.0f, 0.0f, 0.0f);

    glBegin(GL_QUADS);
    glVertex3f(800.0,        -yb,        0); glVertex3f(800.0 + xb,   -yb,        0);
    glVertex3f(800.0 + xb,   600.0 + yb, 0); glVertex3f(800.0,         600.0 + yb, 0);
    glEnd();
    glBegin(GL_QUADS);
    glVertex3f(-xb,  -yb,        0); glVertex3f(0.0,  -yb,        0);
    glVertex3f(0.0,   600.0 + yb, 0); glVertex3f(-xb,   600.0 + yb, 0);
    glEnd();
    glBegin(GL_QUADS);
    glVertex3f(-xb,        600.0,        0); glVertex3f(800.0 + xb, 600.0,        0);
    glVertex3f(800.0 + xb, 600.0 + yb,   0); glVertex3f(-xb,        600.0 + yb,   0);
    glEnd();
    glBegin(GL_QUADS);
    glVertex3f(-xb,        -yb,  0); glVertex3f(800.0 + xb, -yb,  0);
    glVertex3f(800.0 + xb,  0.0, 0); glVertex3f(-xb,         0.0, 0);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
}

static void draw_splash(SDL_Window* window) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glDisable(GL_LIGHTING);
    glColor3f(1, 1, 1);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.4f);

    draw_black_borders();

    if (splash_screen) {
        glBindTexture(GL_TEXTURE_2D, splash_screen);
        glBegin(GL_QUADS);
        glTexCoord2f(0, 1); glVertex3f(  0,   0, -127);
        glTexCoord2f(1, 1); glVertex3f(800,   0, -127);
        glTexCoord2f(1, 0); glVertex3f(800, 600, -127);
        glTexCoord2f(0, 0); glVertex3f(  0, 600, -127);
        glEnd();
    }

    swap_buffers(window);
}

static void draw_frame(SDL_Window* window) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glDisable(GL_LIGHTING);
    glColor3f(1, 1, 1);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.6f);

    glBindTexture(GL_TEXTURE_2D, background);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 1); glVertex3f(  0,   0, -127);
    glTexCoord2f(1, 1); glVertex3f(800,   0, -127);
    glTexCoord2f(1, 0); glVertex3f(800, 600, -127);
    glTexCoord2f(0, 0); glVertex3f(  0, 600, -127);
    glEnd();

    mini_bubble_manager->draw();
    bubble_manager->draw();
    scene_manager->draw();
    seabed->draw();
    fish_manager->draw();
    water_surface->draw();

    draw_black_borders();

    if (show_mouse) {
        glAlphaFunc(GL_GREATER, 0.4f);
        glBindTexture(GL_TEXTURE_2D, mouse_tex);
        glBegin(GL_QUADS);
        glTexCoord2f(0.0, 1.0); glVertex3f((float)(mouse_x - 50),           (float)(mouse_y - 119 + 50), 0);
        glTexCoord2f(1.0, 1.0); glVertex3f((float)(mouse_x + 146 - 50),     (float)(mouse_y - 119 + 50), 0);
        glTexCoord2f(1.0, 0.0); glVertex3f((float)(mouse_x + 146 - 50),     (float)(mouse_y + 50),        0);
        glTexCoord2f(0.0, 0.0); glVertex3f((float)(mouse_x - 50),           (float)(mouse_y + 50),        0);
        glEnd();
    }

    swap_buffers(window);
}

static void update_game(double millis) {
    water_surface->update(millis);
    seabed->update(millis);
    mini_bubble_manager->update(millis);
    bubble_manager->update(millis);
    fish_manager->update(millis);
    scene_manager->update(millis);

    time_until_mini_bubble -= millis;
    if (time_until_mini_bubble <= 0.0) {
        time_until_mini_bubble += 10000.0 + (rand() % 41) * 500.0;
        mini_bubble_manager->add_bubble(rand() % 800, 600 - 550, rand() % 41 - 20);
    }

    music_timer += millis;
    if (music_timer > MUSIC_INTERVAL_MS) {
        background_music->play_random_track();
        music_timer = 0.0;
    }
}

/* ---- SDL_Renderer fallback (embedded preview pane without GL) ---- */

typedef struct {
    const unsigned char* data;
    size_t size;
    size_t pos;
} PngMemReader;

static void png_read_mem_cb(png_structp png_ptr, png_bytep out, png_size_t count) {
    PngMemReader* s = (PngMemReader*)png_get_io_ptr(png_ptr);
    if (s->pos + count > s->size) { png_error(png_ptr, "read past end"); return; }
    memcpy(out, s->data + s->pos, count);
    s->pos += count;
}

static SDL_Texture* load_sdl_texture(SDL_Renderer* renderer, TarArchive* archive,
                                     const char* path) {
    size_t size = 0;
    void*  raw  = tar_load(archive, path, &size);
    if (!raw) return nullptr;

    const unsigned char* data = (const unsigned char*)raw;
    SDL_Texture* tex = nullptr;

    if (size < 8 || png_sig_cmp(data, 0, 8) != 0) { free(raw); return nullptr; }

    png_structp png_ptr = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    if (!png_ptr) { free(raw); return nullptr; }

    png_infop info_ptr = png_create_info_struct(png_ptr);
    if (!info_ptr) { png_destroy_read_struct(&png_ptr, NULL, NULL); free(raw); return nullptr; }

    if (setjmp(png_jmpbuf(png_ptr))) {
        png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
        free(raw);
        return nullptr;
    }

    PngMemReader st = { data + 8, size - 8, 0 };
    png_set_read_fn(png_ptr, &st, png_read_mem_cb);
    png_set_sig_bytes(png_ptr, 8);
    png_read_png(png_ptr, info_ptr,
        PNG_TRANSFORM_STRIP_16 | PNG_TRANSFORM_PACKING | PNG_TRANSFORM_EXPAND, NULL);

    int w  = (int)png_get_image_width(png_ptr, info_ptr);
    int h  = (int)png_get_image_height(png_ptr, info_ptr);
    int ch = (int)png_get_channels(png_ptr, info_ptr);
    png_bytep* rows = png_get_rows(png_ptr, info_ptr);

    if (ch >= 3) {
        int pitch = w * ch;
        unsigned char* pixels = (unsigned char*)malloc((size_t)(pitch * h));
        if (pixels) {
            for (int j = 0; j < h; j++)
                memcpy(pixels + j * pitch, rows[j], (size_t)pitch);
            Uint32 fmt = (ch == 4) ? SDL_PIXELFORMAT_RGBA32 : SDL_PIXELFORMAT_RGB24;
            SDL_Surface* surf = SDL_CreateRGBSurfaceWithFormatFrom(pixels, w, h, ch * 8, pitch, fmt);
            if (surf) {
                tex = SDL_CreateTextureFromSurface(renderer, surf);
                SDL_FreeSurface(surf);
            }
            free(pixels);
        }
    }

    png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
    free(raw);
    return tex;
}

/* Fallback render loop for the preview pane: shows a static background.
 * No audio, no animation — SDL_Renderer (software) only. */
static int run_preview_loop(SDL_Window* window, TarArchive* archive) {
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (!renderer) {
        fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Texture* bg = load_sdl_texture(renderer, archive, BACKGROUND);

    bool running = true;
    while (running) {
        SDL_PumpEvents();
        SDL_Event ev;
        while (SDL_PeepEvents(&ev, 1, SDL_GETEVENT, SDL_QUIT, SDL_QUIT) > 0)
            running = false;

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        if (bg) {
            int w, h;
            SDL_GetWindowSize(window, &w, &h);
            SDL_Rect dst = { 0, 0, w, h };
            SDL_RenderCopy(renderer, bg, NULL, &dst);
        }
        SDL_RenderPresent(renderer);
        SDL_Delay(50);
    }

    if (bg) SDL_DestroyTexture(bg);
    SDL_DestroyRenderer(renderer);
    return 0;
}

/* ---- Entry point ---- */

int main(int argc, char** argv) {

    /* Load settings from xfconf (falls back to defaults when unavailable). */
    bool   enabled_scenes[14];
    double master_volume      = 0.5;
    double music_volume       = 0.8;
    double bubbling_volume    = 0.4;
    double scene_sound_volume = 0.7;
    double click_sound_volume = 0.8;
    double seabed_frequency   = 1.0;
    double fish_frequency     = 0.2;
    double bubble_frequency   = 0.5;
    for (int i = 0; i < 14; i++) enabled_scenes[i] = true;

#ifdef HAVE_XFCONF
    load_settings(enabled_scenes, &master_volume, &music_volume, &bubbling_volume,
                  &scene_sound_volume, &click_sound_volume,
                  &seabed_frequency, &fish_frequency, &bubble_frequency);
#endif

    srand((unsigned int)time(nullptr));

    /* Detect screensaver protocol (XFCE / xscreensaver).
     * See platform.h for porting notes. */
    unsigned long host_window_id = 0;
    embedded_mode = detect_embedded_mode(argc, argv, &host_window_id);

    if (embedded_mode && host_window_id) {
        char buf[32];
        snprintf(buf, sizeof(buf), "%lu", host_window_id);
        setenv("SDL_WINDOWID", buf, 1);
    }

    /* Locate media.tar — try several candidate paths in order. */
    TarArchive* archive = nullptr;
    {
        char path[512];
        const char* slash = strrchr(argv[0], '/');
        if (slash) {
            size_t dir_len = (size_t)(slash - argv[0]);
            if (dir_len + 11 < sizeof(path)) {
                memcpy(path, argv[0], dir_len);
                memcpy(path + dir_len, "/media.tar", 11);
                archive = tar_open(path);
            }
        }
#ifdef DATADIR
        if (!archive)
            archive = tar_open(DATADIR "/diddls-badeurlaub/media.tar");
#endif
        if (!archive)
            archive = tar_open("media.tar");
    }
    if (!archive) {
        fprintf(stderr, "diddl: cannot open media.tar\n");
        return 1;
    }

    pngtexture_set_archive(archive);
    AudioSource::set_archive(archive);
    Bubble::load_sounds();
    Fish::load_sounds();

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,   16);
    SDL_GL_SetAttribute(SDL_GL_RED_SIZE,     8);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE,   8);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE,    8);

    Uint32 win_flags = SDL_WINDOW_OPENGL;
    if (!embedded_mode)
        win_flags |= (fullscreen?SDL_WINDOW_FULLSCREEN_DESKTOP:0);

    SDL_Window* window = nullptr;
    if (embedded_mode && host_window_id) {
        window = SDL_CreateWindowFrom((void*)host_window_id);
    } else {
        window = SDL_CreateWindow("Diddls Badeurlaub",
                                  SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                  win_width, win_height, win_flags);
    }
    if (!window) {
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_GLContext gl_ctx = SDL_GL_CreateContext(window);
    if (!gl_ctx) {
        if (embedded_mode && host_window_id) {
            /* SDL rejects GL context creation on foreign windows (no SDL_WINDOW_OPENGL flag).
             * Try to create a GLX context directly on the host X11 window.
             * Platform note: this block is Linux/X11 specific. See platform.h. */
            SDL_SysWMinfo wm;
            SDL_VERSION(&wm.version);
            bool glx_ok = false;
            if (SDL_GetWindowWMInfo(window, &wm) && wm.subsystem == SDL_SYSWM_X11) {
                Display* dpy  = wm.info.x11.display;
                Window   xwin = wm.info.x11.window;
                XWindowAttributes xwa;
                if (XGetWindowAttributes(dpy, xwin, &xwa)) {
                    XVisualInfo vi_tpl = {};
                    vi_tpl.visualid = XVisualIDFromVisual(xwa.visual);
                    int n = 0;
                    XVisualInfo* vi = XGetVisualInfo(dpy, VisualIDMask, &vi_tpl, &n);
                    if (vi && n > 0) {
                        int has_gl = 0;
                        glXGetConfig(dpy, vi, GLX_USE_GL, &has_gl);
                        if (has_gl) {
                            GLXContext ctx = glXCreateContext(dpy, vi, NULL, GL_TRUE);
                            if (ctx && glXMakeCurrent(dpy, xwin, ctx)) {
                                int db = 0;
                                glXGetConfig(dpy, vi, GLX_DOUBLEBUFFER, &db);
                                g_glx_dpy          = dpy;
                                g_glx_ctx          = ctx;
                                g_glx_win          = xwin;
                                g_glx_doublebuffer = (db != 0);
                                glx_ok             = true;
                            } else if (ctx) {
                                glXDestroyContext(dpy, ctx);
                            }
                        }
                        XFree(vi);
                    }
                }
            }
            if (!glx_ok) {
                int ret = run_preview_loop(window, archive);
                tar_close(archive);
                SDL_DestroyWindow(window);
                SDL_Quit();
                return ret;
            }
        } else {
            fprintf(stderr, "SDL_GL_CreateContext: %s\n", SDL_GetError());
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 1;
        }
    }

    if (gl_ctx) {
        SDL_GL_SetSwapInterval(1);
    } else {
        /* GLX direct path: request vsync via extension (best-effort). */
        typedef void (*PFNGLXSWAPINTERVALEXT)(Display*, GLXDrawable, int);
        PFNGLXSWAPINTERVALEXT fn = (PFNGLXSWAPINTERVALEXT)
            glXGetProcAddress((const GLubyte*)"glXSwapIntervalEXT");
        if (fn) fn(g_glx_dpy, g_glx_win, 1);
    }
    SDL_ShowCursor(SDL_DISABLE);

    SDL_GetWindowSize(window, &win_width, &win_height);
    init_gl();
    handle_resize(win_width, win_height);

    splash_screen = loadTextureFromPNG(SPLASHSCREEN);
    draw_splash(window);

    background = loadTextureFromPNG(BACKGROUND);
    mouse_tex  = loadTextureFromPNG(CURSOR);
    water_animation.load_from_files(WASSER, 80, 40);

    background_music    = new BackgroundMusic(music_volume * master_volume);
    water_surface       = new Sprite(&water_animation, 0.0, 600.0 - 231);
    mini_bubble_manager = new MiniBubbleManager;
    bubble_manager      = new BubbleManager(bubble_frequency, click_sound_volume * master_volume);
    fish_manager        = new FishManager(fish_frequency, click_sound_volume * master_volume);
    seabed              = new SeabedManager(seabed_frequency);
    scene_manager       = new SceneManager(mini_bubble_manager, enabled_scenes,
                                           scene_sound_volume * master_volume,
                                           click_sound_volume * master_volume);
    scene_manager->set_finished_callback(advance_scene);
    scene_manager->start();

    ALuint bubbling_buf = AudioSource::loadBuffer(BLUBBERN);
    bubbling_sound = new AudioSource(bubbling_buf, true);
    if (bubbling_sound) {
        bubbling_sound->set_volume(bubbling_volume * master_volume);
        bubbling_sound->play();
    }

    background_music->play_random_track();
    music_timer = 0.0;

    glDeleteTextures(1, &splash_screen);
    splash_screen = 0;

    /* ---- Main loop ---- */
    bool running = true;
    Uint32 prev_ticks = SDL_GetTicks();

    while (running) {
        SDL_Event event;
        if (embedded_mode) {
            /* Don't consume events in embedded mode — the parent owns the window. */
            SDL_PumpEvents();
            while (SDL_PeepEvents(&event, 1, SDL_GETEVENT, SDL_QUIT, SDL_QUIT) > 0)
                running = false;
        } else {
            while (SDL_PollEvent(&event)) {
                switch (event.type) {
                case SDL_QUIT:
                    running = false;
                    break;

                case SDL_KEYDOWN:
                    switch (event.key.keysym.sym) {
                    case SDLK_ESCAPE:
                        running = false;
                        break;
                    case SDLK_m:
                        toggle_mute();
                        break;
                    case SDLK_UP:
                    case SDLK_LEFT:
                        if (scene_manager) scene_manager->start_previous();
                        break;
                    case SDLK_DOWN:
                    case SDLK_RIGHT:
                        if (scene_manager) scene_manager->start();
                        break;
                    case SDLK_F4:
                    case SDLK_F5:
                        if (fullscreen) {
                            SDL_SetWindowFullscreen(window, 0);
                            SDL_SetWindowSize(window, 800, 600);
                            fullscreen = false;
                        } else {
                            SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
                            fullscreen = true;
                        }
                        break;
                    default:
                        break;
                    }
                    break;

                case SDL_MOUSEMOTION:
                    update_mouse_coords(event.motion.x, event.motion.y);
                    break;

                case SDL_MOUSEBUTTONDOWN:
                    if (event.button.button == SDL_BUTTON_RIGHT) {
                        running = false;
                    } else if (event.button.button == SDL_BUTTON_LEFT) {
                        double cx = (double)event.button.x / win_width  * gl_width  - (gl_width  - 800.0) / 2.0;
                        double cy = gl_height - (double)event.button.y / win_height * gl_height - (gl_height - 600.0) / 2.0;
                        process_click(cx, cy);
                    }
                    break;

                case SDL_WINDOWEVENT:
                    if (event.window.event == SDL_WINDOWEVENT_LEAVE) {
                        show_mouse = false;
                    } else if (event.window.event == SDL_WINDOWEVENT_RESIZED
                            || event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
                        handle_resize(event.window.data1, event.window.data2);
                    }
                    break;

                default:
                    break;
                }
            }
        }

        Uint32 now     = SDL_GetTicks();
        double elapsed = (double)(now - prev_ticks);
        prev_ticks     = now;

        if (elapsed > 0.0)
            update_game(elapsed);

        draw_frame(window);

        if (embedded_mode) {
            Uint32 frame_ms = SDL_GetTicks() - now;
            if (frame_ms < 16)
                SDL_Delay(16 - frame_ms);
        }
    }

    /* ---- Cleanup ---- */
    delete scene_manager;
    delete bubbling_sound;
    delete background_music;
    delete fish_manager;
    delete bubble_manager;
    delete seabed;
    delete mini_bubble_manager;
    delete water_surface;

    AudioSource::shutdown();
    tar_close(archive);

    if (g_glx_ctx) {
        glXMakeCurrent(g_glx_dpy, None, NULL);
        glXDestroyContext(g_glx_dpy, g_glx_ctx);
    } else {
        SDL_GL_DeleteContext(gl_ctx);
    }
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
