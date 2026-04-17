#include <stdio.h>

#include "diddl_delphinschaukel.h"
#include "media.h"

DiddlDelphinschaukel::DiddlDelphinschaukel(ALuint summen_buffer, double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume) {
	callback = 0;
	
	delphin_anim.load_from_files(DIDDL_DELPHINSCHAUKEL_DELPHIN,70,27);
	delphin = new Sprite(&delphin_anim, -delphin_anim.get_width(), 600.0-110.0, 70, 0);	
	delphin->set_loop_callback(this);

	delphin_start_cuddle_anim.load_from_files(DIDDL_DELPHINSCHAUKEL_DELPHIN_START_SCHMUSEN,70,27);
	delphin_start_cuddle = new Sprite(&delphin_start_cuddle_anim, -delphin_start_cuddle_anim.get_width(), 600.0-110.0, 70, 0);	
	delphin_start_cuddle->set_loop_callback(this);
	
	delphin_cuddle_anim.load_from_files(DIDDL_DELPHINSCHAUKEL_DELPHIN_SCHMUSEN,70,27);
	delphin_cuddle = new Sprite(&delphin_cuddle_anim, -delphin_cuddle_anim.get_width(), 600.0-110.0, 70, 0);	
	//delphin_cuddle->set_loop_callback(this);
	
	humming = new AudioSource(summen_buffer, true);
	if (humming != 0) {
		humming->set_volume(scene_sound_volume);
	}
	cuddle_buffer = AudioSource::loadBuffer(DIDDL_DELPHINSCHAUKEL_SCHMUSESOUND);
	cuddle = new AudioSource(cuddle_buffer);
	if (cuddle != 0) {
		cuddle->set_volume(click_sound_volume);
	}
	
	active = false;
	should_start_cuddling = false;
	is_starting_cuddle = false;
	is_cuddling = false;
}

bool DiddlDelphinschaukel::is_active() {
	return active;
}

DiddlDelphinschaukel::~DiddlDelphinschaukel() {
	if (humming != 0) {
		humming->stop();
		delete humming;
		humming = 0;
	}
	if (cuddle != 0) {
		cuddle->stop();
		delete cuddle;
		cuddle = 0;
	}
	if (delphin != 0) {
		delete delphin;
		delphin = 0;
	}
	if (delphin_start_cuddle != 0) {
		delete delphin_start_cuddle;
		delphin_start_cuddle = 0;
	}
	if (delphin_cuddle != 0) {
		delete delphin_cuddle;
		delphin_cuddle = 0;
	}
}
	
void DiddlDelphinschaukel::update(double millis) {
	if (delphin == 0 || delphin_start_cuddle == 0 || delphin_cuddle == 0 || !active)
		return;
	bool finished = false;
	if (is_cuddling) {
		delphin_cuddle->update(millis);
		finished = (delphin_cuddle->get_x() >= 800.0);
	}else if (is_starting_cuddle) {
		delphin_start_cuddle->update(millis);
		finished = (delphin_start_cuddle->get_x() >= 800.0);
	}else{
		delphin->update(millis);
		finished = (delphin->get_x() >= 800.0);
	}
	
	if (finished) {
		this->stop();
		if (callback!=0) {
			callback();
		}
	}
}

void DiddlDelphinschaukel::stop() {
	this->active = false;
	if (humming != 0) {
		humming->stop();
	}
	if (cuddle != 0) {
		cuddle->stop();
	}	
}

void DiddlDelphinschaukel::draw() {
	if (delphin == 0 || delphin_start_cuddle == 0 || delphin_cuddle == 0 || !active)
		return;
	if (is_cuddling) {
		delphin_cuddle->draw();
	}else if (is_starting_cuddle) {
		delphin_start_cuddle->draw();
	}else{
		delphin->draw();
	}
}

void DiddlDelphinschaukel::start() {
	if (delphin == 0 || delphin_start_cuddle == 0 || delphin_cuddle == 0)
		return;
	delphin->set_position(-delphin_anim.get_width(), delphin->get_y());
	if (humming != 0) {
		humming->play();
	}
	delphin->set_anim_time(0.0);
	delphin_start_cuddle->set_anim_time(0.0);
	delphin_cuddle->set_anim_time(0.0);
	active = true;
	should_start_cuddling = false;
	is_starting_cuddle = false;
	is_cuddling = false;
}

void DiddlDelphinschaukel::mute() {
	if (humming != 0) {
		humming->set_volume(0.0);
	}
	if (cuddle != 0) {
		cuddle->set_volume(0.0);
	}
}

void DiddlDelphinschaukel::unmute() {
	if (humming != 0) {
		humming->set_volume(get_scene_sound_volume());
	}
	if (cuddle != 0) {
		cuddle->set_volume(get_click_sound_volume());
	}
}

void DiddlDelphinschaukel::set_finished_callback(void (*callback)()) {
	this->callback = callback;
}

void DiddlDelphinschaukel::click(double x, double y) {
	if (!active || delphin == 0) {
		return;
	}
	if (x >= delphin->get_x() && x < delphin->get_x() + delphin_anim.get_width()
			&& y >= delphin->get_y()-delphin_anim.get_height() && y < delphin->get_y()
			&& !should_start_cuddling) {
		should_start_cuddling = true;
	}
}

void DiddlDelphinschaukel::on_animation_loop_finished(double millis_left) {
	if (delphin == 0 || delphin_start_cuddle == 0 || delphin_cuddle == 0)
		return;
	if (should_start_cuddling && !is_starting_cuddle) {
		is_starting_cuddle = true;
		delphin_start_cuddle->set_position(delphin->get_x(),delphin_start_cuddle->get_y());
		//delphin_start_cuddle->update(millis_left);
		if (humming != 0) {
			humming->stop();
		}
		if (cuddle != 0) {
			cuddle->play();
		}
	}else if (is_starting_cuddle && !is_cuddling) {
		is_cuddling = true;
		delphin_cuddle->set_position(delphin_start_cuddle->get_x(),delphin_cuddle->get_y());
		//delphin_cuddle->update(millis_left);
	}
	//printf("call.\n");
	update(millis_left);
}

