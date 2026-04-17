#include <GL/gl.h>

#include "sprite.h"
#include "scene.h"

Sprite::Sprite(Animation* animation, double start_x, double start_y,
               double vel_x, double vel_y, double anim_start, bool mirror)
    : x(start_x), y(start_y), z(0.0),
      vx(vel_x), vy(vel_y),
      anim_time(anim_start),
      anim(animation),
      mirrored(mirror),
      loop_callback_scene(nullptr)
{}

Sprite::~Sprite() {}

void Sprite::set_position(double px, double py) { x = px; y = py; }
double Sprite::get_x() const { return x; }
double Sprite::get_y() const { return y; }

int Sprite::get_width() {
    return anim ? anim->get_width() : 0;
}

int Sprite::get_height() {
    return anim ? anim->get_height() : 0;
}

void Sprite::set_speed(double vel_x, double vel_y) { vx = vel_x; vy = vel_y; }
double Sprite::get_x_speed() { return vx; }
double Sprite::get_y_speed() { return vy; }

void Sprite::set_anim_time(double t) { anim_time = t; }
double Sprite::get_anim_time() const { return anim_time; }

void Sprite::set_mirrored(bool m) { mirrored = m; }

void Sprite::set_loop_callback(Scene* scene) { loop_callback_scene = scene; }

void Sprite::onClick() {}

void Sprite::click(double cx, double cy) {
    if (!anim)
        return;
    if (cx >= x && cx < x + anim->get_width()
            && cy >= y - anim->get_height() && cy < y) {
        onClick();
    }
}

void Sprite::update(double millis) {
    x += vx * millis / 1000.0;
    y += vy * millis / 1000.0;
    anim_time += millis;

    if (anim) {
        if (anim_time >= anim->get_loop_time() && loop_callback_scene) {
            double remainder = anim_time - anim->get_loop_time();
            anim_time = 0.0;
            loop_callback_scene->on_animation_loop_finished(remainder);
            return;
        }
        while (anim_time >= anim->get_loop_time())
            anim_time -= anim->get_loop_time();
    }
}

void Sprite::draw() {
    if (!anim)
        return;
    GLuint frame = anim->get_frame((int)anim_time);
    if (frame == 0 || frame == (GLuint)-1)
        return;

    glBindTexture(GL_TEXTURE_2D, frame);
    glBegin(GL_QUADS);
    glTexCoord2f(mirrored ? 1.0f : 0.0f, 1.0f); glVertex3f((float)x,                    (float)(y - anim->get_height()), (float)z);
    glTexCoord2f(mirrored ? 0.0f : 1.0f, 1.0f); glVertex3f((float)(x + anim->get_width()), (float)(y - anim->get_height()), (float)z);
    glTexCoord2f(mirrored ? 0.0f : 1.0f, 0.0f); glVertex3f((float)(x + anim->get_width()), (float)y,                        (float)z);
    glTexCoord2f(mirrored ? 1.0f : 0.0f, 0.0f); glVertex3f((float)x,                    (float)y,                        (float)z);
    glEnd();
}
