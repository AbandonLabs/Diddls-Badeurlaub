#include <stdio.h>
#include <stdlib.h>

#include "diddl_fisch.h"
#include "media.h"

DiddlFisch::DiddlFisch(ALuint atmen_buffer, MiniBubbleManager* mini_bubbles, double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume) {
	callback = 0;
	
	fisch_anim.load_from_files(DIDDL_FISCH_ANIMATION,70,25);
	fisch = new Sprite(&fisch_anim, 800.0, 600.0-300.0, -40, 0);	

	breathing = new AudioSource(atmen_buffer, true);
	if (breathing != 0) {
		breathing->set_volume(scene_sound_volume);
	}
	jippie_buffer = AudioSource::loadBuffer(DIDDL_FISCH_JIPPIE);
	jippie = new AudioSource(jippie_buffer);
	if (jippie != 0) {
		jippie->set_volume(click_sound_volume);
	}
	
	this->mini_bubbles = mini_bubbles;
	
	active = false;
	got_speed_up = false;
	time_until_mini_bubble = 1500.0;
}

bool DiddlFisch::is_active() {
	return active;
}

DiddlFisch::~DiddlFisch() {
	if (breathing != 0) {
		breathing->stop();
		delete breathing;
		breathing = 0;
	}
	if (jippie != 0) {
		jippie->stop();
		delete jippie;
		jippie = 0;
	}
	if (fisch != 0) {
		delete fisch;
		fisch = 0;
	}
}
	
void DiddlFisch::update(double millis) {
	if (fisch == 0 || !active)
		return;
	time_until_mini_bubble -= millis;
	bool create_miniblase = false;
	if (time_until_mini_bubble <= 0.0) {
		time_until_mini_bubble += 1500.0;
		create_miniblase = true;
	}
	fisch->update(millis);
	if (create_miniblase && this->mini_bubbles != 0) {
		this->mini_bubbles->add_bubble(fisch->get_x()+80.0,fisch->get_y()-40.0,25.0+(rand()%6));
	}
	if (fisch->get_x() <= -fisch_anim.get_width()) {
		this->stop();
		if (callback!=0) {
			callback();
		}
	}
}

void DiddlFisch::stop() {
	this->active = false;
	if (breathing != 0) {
		breathing->stop();
	}
	if (jippie != 0) {
		jippie->stop();
	}
}

void DiddlFisch::draw() {
	if (fisch == 0 || !active)
		return;
	fisch->draw();
}

void DiddlFisch::start() {
	if (fisch == 0)
		return;
	fisch->set_position(800.0, fisch->get_y());
	fisch->set_anim_time(0.0);
	fisch->set_speed(-40.0, 0.0);
	active = true;
	got_speed_up = false;
	if (breathing != 0) {
		breathing->play();
	}
	time_until_mini_bubble = 1500.0;
}

void DiddlFisch::mute() {
	if (breathing != 0) {
		breathing->set_volume(0.0);
	}
	if (jippie != 0) {
		jippie->set_volume(0.0);
	}
}

void DiddlFisch::unmute() {
	if (breathing != 0) {
		breathing->set_volume(get_scene_sound_volume());
	}
	if (jippie != 0) {
		jippie->set_volume(get_click_sound_volume());
	}
}

void DiddlFisch::set_finished_callback(void (*callback)()) {
	this->callback = callback;
}

void DiddlFisch::click(double x, double y) {
	if (!active || fisch == 0) {
		return;
	}
	if (x >= fisch->get_x() && x < fisch->get_x() + fisch_anim.get_width()
			&& y >= fisch->get_y()-fisch_anim.get_height() && y < fisch->get_y()
			&& !got_speed_up) {
		got_speed_up = true;
		fisch->set_speed(-160.0, 0.0);
		if (jippie != 0) {
			jippie->play();
		}
	}
}

void DiddlFisch::on_animation_loop_finished(double millis_left) {
	update(millis_left);
}

