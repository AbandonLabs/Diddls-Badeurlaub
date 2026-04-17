#include <stdio.h>

#include "diddl_logo.h"
#include "media.h"

DiddlLogo::DiddlLogo(double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume) {
	callback = 0;
	
	logo_anim.load_from_files(DIDDL_LOGO_LUFTBLASE,70,15);
	logo = new Sprite(&logo_anim, -logo_anim.get_width(), 600.0-300.0, 50, 0);	
	
	tusch_buffer = AudioSource::loadBuffer(DIDDL_LOGO_TUSCH);
	tusch = new AudioSource(tusch_buffer);
	if (tusch != 0) {
		tusch->set_volume(click_sound_volume);
	}

	active = false;
}

bool DiddlLogo::is_active() {
	return active;
}

DiddlLogo::~DiddlLogo() {
	if (tusch != 0) {
		tusch->stop();
		delete tusch;
		tusch = 0;
	}
	if (logo != 0) {
		delete logo;
		logo = 0;
	}
}
	
void DiddlLogo::update(double millis) {
	if (logo == 0 || !active)
		return;

	logo->update(millis);

	if (logo->get_x() >= 800.0) {
		this->stop();
		if (callback!=0) {
			callback();
		}
	}
}

void DiddlLogo::stop() {
	this->active = false;
	if (tusch != 0) {
		tusch->stop();
	}
}

void DiddlLogo::draw() {
	if (logo == 0 || !active)
		return;
	logo->draw();
}

void DiddlLogo::start() {
	if (logo == 0)
		return;
	logo->set_position(-logo_anim.get_width(), logo->get_y());
	logo->set_anim_time(0.0);
	active = true;
}

void DiddlLogo::mute() {
	if (tusch != 0) {
		tusch->set_volume(0.0);
	}
}

void DiddlLogo::unmute() {
	if (tusch != 0) {
		tusch->set_volume(get_click_sound_volume());
	}
}

void DiddlLogo::set_finished_callback(void (*callback)()) {
	this->callback = callback;
}

void DiddlLogo::click(double x, double y) {
	if (!active || logo == 0) {
		return;
	}
	if (x >= logo->get_x() && x < logo->get_x() + logo_anim.get_width()
			&& y >= logo->get_y()-logo_anim.get_height() && y < logo->get_y()) {
		if (tusch != 0) {
			if (!tusch->is_playing()) {
				tusch->play();
			}
		}
	}
}

void DiddlLogo::on_animation_loop_finished(double millis_left) {
	update(millis_left);
}

