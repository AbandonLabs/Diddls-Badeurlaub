#include <stdio.h>

#include "diddl_fass.h"
#include "media.h"

DiddlFass::DiddlFass(double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume) {
	callback = 0;
	
	fass_anim.load_from_files(DIDDL_FASS_ANIMATION,70,21);
	fass = new Sprite(&fass_anim, 800.0, 600.0-140.0, -40, 0);	
	fass->set_loop_callback(this);
	fass_ups = 0;
	fass_ups_anim.load_from_files(DIDDL_FASS_UPS,70,30);
	fass_ups = new Sprite(&fass_ups_anim, 800.0, 600.0-140, 0, 0);
	fass_ups->set_loop_callback(this);
	
	upsala_buffer = AudioSource::loadBuffer(DIDDL_FASS_UPSALA);
	upsala = new AudioSource(upsala_buffer);
	if (upsala != 0) {
		upsala->set_volume(click_sound_volume);
	}
	
	active = false;
	should_say_upsala = false;
	is_saying_upsala = false;
	time_until_upsala_sound = -1.0;
}

bool DiddlFass::is_active() {
	return active;
}

DiddlFass::~DiddlFass() {
	if (upsala != 0) {
		upsala->stop();
		delete upsala;
		upsala = 0;
	}
	if (fass != 0) {
		delete fass;
		fass = 0;
	}
	if (fass_ups != 0) {
		delete fass_ups;
		fass_ups = 0;
	}
}
	
void DiddlFass::update(double millis) {
	if (fass == 0 || fass_ups == 0 || !active)
		return;
	if (is_saying_upsala) {
		fass_ups->update(millis);
		if (time_until_upsala_sound > 0.0) {
			time_until_upsala_sound -= millis;
			if (time_until_upsala_sound <= 0.0 && upsala != 0) {
				upsala->play();
			}
		}
	}else{
		time_until_upsala_sound = -1.0;
		fass->update(millis);
		if (fass->get_x() <= -fass_anim.get_width()) {
			this->stop();
			if (callback!=0) {
				callback();
			}
		}
	}
}

void DiddlFass::stop() {
	this->active = false;
	if (upsala != 0) {
		upsala->stop();
	}
}

void DiddlFass::draw() {
	if (fass == 0 || fass_ups == 0 || !active)
		return;
	if (is_saying_upsala) {
		fass_ups->draw();
	}else{
		fass->draw();
	}
}

void DiddlFass::start() {
	if (fass_ups == 0 || fass == 0)
		return;
	fass->set_position(800.0, fass->get_y());
	fass->set_anim_time(0.0);
	fass_ups->set_anim_time(0.0);
	active = true;
	should_say_upsala = false;
	is_saying_upsala = false;
}

void DiddlFass::mute() {
	if (upsala != 0) {
		upsala->set_volume(0.0);
	}
}

void DiddlFass::unmute() {
	if (upsala != 0) {
		upsala->set_volume(get_click_sound_volume());
	}
}


void DiddlFass::set_finished_callback(void (*callback)()) {
	this->callback = callback;
}

void DiddlFass::click(double x, double y) {
	if (!active || fass == 0) {
		return;
	}
	if (x >= fass->get_x() && x < fass->get_x() + fass_anim.get_width()
			&& y >= fass->get_y()-fass_anim.get_height() && y < fass->get_y()
			&& !is_saying_upsala) {
		should_say_upsala = true;
	}
}

void DiddlFass::on_animation_loop_finished(double millis_left) {
	if (fass_ups == 0 || fass == 0)
		return;
	if (should_say_upsala) {
		is_saying_upsala = true;
		should_say_upsala = false;
		fass_ups->set_position(fass->get_x(),fass_ups->get_y());
		//fass_ups->update(millis_left);
		if (upsala != 0) {
			time_until_upsala_sound = 70.0*8.0;
		}
	}else if (is_saying_upsala) {
		is_saying_upsala = false;
		should_say_upsala = false;
		fass->set_position(fass_ups->get_x(),fass->get_y());
		//fass->update(millis_left);
		if (upsala != 0) {
			time_until_upsala_sound = -1.0;
			upsala->stop();
		}
	}
	//printf("call.\n");
	update(millis_left);
}

