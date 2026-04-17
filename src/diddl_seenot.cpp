#include <stdio.h>

#include "diddl_seenot.h"
#include "media.h"


DiddlSeenot::DiddlSeenot(double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume), fish_callback() {
	callback = 0;
	fish_callback.set_seenot(this);
	
	seenot1_anim.load_from_files(DIDDL_SEENOT_ANIMATION1,70,18);
	seenot1 = new Sprite(&seenot1_anim, 800.0, 600.0-30.0, -40, 0);	
	seenot1->set_loop_callback(this);

	seenot2_anim.load_from_files(DIDDL_SEENOT_ANIMATION2,70,18);
	seenot2 = new Sprite(&seenot2_anim, 800.0, 600.0-30.0, -40, 0);
	seenot2->set_loop_callback(this);

	seenot3_anim.load_from_files(DIDDL_SEENOT_ANIMATION3,70,18);
	seenot3 = new Sprite(&seenot3_anim, 800.0, 600.0-30.0, -40, 0);	

	fisch1_anim.load_from_files(DIDDL_SEENOT_FISCH1,70,24);
	fisch1 = new Sprite(&fisch1_anim, 800.0+255.0, 600.0-240.0, -40, 0);	

	fisch2_anim.load_from_files(DIDDL_SEENOT_FISCH2,70,24);
	fisch2 = new Sprite(&fisch2_anim, 800.0+255.0, 600.0-240.0, -80, 0);	
	fisch2->set_loop_callback(&fish_callback);

	fisch3_anim.load_from_files(DIDDL_SEENOT_FISCH3,70,24);
	fisch3 = new Sprite(&fisch3_anim, 800.0+255.0, 600.0-240.0, -40, 0);	
	
	wind_buffer = AudioSource::loadBuffer(DIDDL_SEENOT_WIND);
	wind = new AudioSource(wind_buffer, true);
	if (wind != 0) {
		wind->set_volume(scene_sound_volume);
	}
	aua_buffer = AudioSource::loadBuffer(DIDDL_SEENOT_AUA);
	aua = new AudioSource(aua_buffer);
	if (aua != 0) {
		aua->set_volume(click_sound_volume);
	}
	
	active = false;
	should_start_biting = false;
	is_biting = false;
	is_screaming = false;
	main_interaction_done = false;
	fish_interaction_done = false;
}

bool DiddlSeenot::is_active() {
	return active;
}

DiddlSeenot::~DiddlSeenot() {
	if (wind != 0) {
		wind->stop();
		delete wind;
		wind = 0;
	}
	if (aua != 0) {
		aua->stop();
		delete aua;
		aua = 0;
	}
	if (seenot1 != 0) {
		delete seenot1;
		seenot1 = 0;
	}
	if (seenot2 != 0) {
		delete seenot2;
		seenot2 = 0;
	}
	if (seenot3 != 0) {
		delete seenot3;
		seenot3 = 0;
	}
	if (fisch1 != 0) {
		delete fisch1;
		fisch1 = 0;
	}
	if (fisch2 != 0) {
		delete fisch2;
		fisch2 = 0;
	}
	if (fisch3 != 0) {
		delete fisch3;
		fisch3 = 0;
	}
}
	
void DiddlSeenot::update(double millis) {
	if (seenot1 == 0 || seenot2 == 0 || seenot3 == 0 || fisch1 == 0 || fisch2 == 0 || fisch3 == 0 || !active)
		return;
	bool tmp_is_biting = is_biting;
	bool finished = update_seenot(millis);
	if (tmp_is_biting == is_biting) {
		update_fish(millis);
	}
	if (finished) {
		this->stop();
		if (callback!=0) {
			callback();
		}
	}
}
	
bool DiddlSeenot::update_seenot(double millis) {
	if (seenot1 == 0 || seenot2 == 0 || seenot3 == 0 || !active)
		return false;
	bool finished = false;
	if (!is_screaming) {
		seenot1->update(millis);
		if (seenot1->get_x() < -seenot1_anim.get_width()) {
			finished = true;
		}
	}else if (!main_interaction_done){
		seenot2->update(millis);
		if (seenot2->get_x() < -seenot2_anim.get_width()) {
			finished = true;
		}
	}else{
		seenot3->update(millis);
		if (seenot3->get_x() < -seenot3_anim.get_width()) {
			finished = true;
		}
	}
	return finished;
}
	
void DiddlSeenot::update_fish(double millis) {
	if (fisch1 == 0 || fisch2 == 0 || fisch3 == 0 || seenot1 == 0 || seenot2 == 0 || !active)
		return;
	if (!is_biting) {
		fisch1->update(millis);
	}else if (!fish_interaction_done){
		fisch2->update(millis);
		if (!is_screaming && fisch2->get_x() < seenot1->get_x() + 235.0) {
			double millis_left_seenot = (seenot1->get_x() + 235.0 - fisch2->get_x()) *1000.0 / 40.0;
			fisch2->set_speed(-40,0);
			fisch2->set_position(seenot1->get_x() + 235.0, fisch2->get_y());
			seenot2->update(millis_left_seenot);
			seenot2->set_position(seenot1->get_x(), seenot2->get_y());
			is_screaming = true;
			if (aua != 0) {
				aua->play();
			}
		}
	}else{
		fisch3->update(millis);
	}
}

void DiddlSeenot::stop() {
	this->active = false;
	if (wind != 0) {
		wind->stop();
	}
	if (aua != 0) {
		aua->stop();
	}	
}

void DiddlSeenot::draw() {
	if (seenot1 == 0 || seenot2 == 0 || seenot3 == 0 || fisch1 == 0 || fisch2 == 0 || fisch3 == 0 || !active)
		return;
	if (!is_screaming) {
		seenot1->draw();
	}else if (!main_interaction_done){
		seenot2->draw();
	}else{
		seenot3->draw();
	}
	if (!is_biting) {
		fisch1->draw();
	}else if (!fish_interaction_done){
		fisch2->draw();
	}else {
		fisch3->draw();
	}
}

void DiddlSeenot::start() {
	if (seenot1 == 0 || seenot2 == 0 || seenot3 == 0 || fisch1 == 0 || fisch2 == 0 || fisch3 == 0)
		return;
	seenot1->set_position(800.0, seenot1->get_y());
	fisch1->set_position(800.0+255.0, fisch1->get_y());
	if (wind != 0) {
		wind->play();
	}
	seenot1->set_anim_time(0.0);
	seenot2->set_anim_time(0.0);
	seenot3->set_anim_time(0.0);
	fisch1->set_anim_time(0.0);
	fisch2->set_anim_time(0.0);
	fisch3->set_anim_time(0.0);
	fisch2->set_speed(-80,0);
	active = true;
	should_start_biting = false;
	is_biting = false;
	is_screaming = false;
	main_interaction_done = false;
	fish_interaction_done = false;
}

void DiddlSeenot::mute() {
	if (wind != 0) {
		wind->set_volume(0.0);
	}
	if (aua != 0) {
		aua->set_volume(0.0);
	}
}

void DiddlSeenot::unmute() {
	if (wind != 0) {
		wind->set_volume(get_scene_sound_volume());
	}
	if (aua != 0) {
		aua->set_volume(get_click_sound_volume());
	}
}

void DiddlSeenot::set_finished_callback(void (*callback)()) {
	this->callback = callback;
}

void DiddlSeenot::click(double x, double y) {
	if (!active || seenot1 == 0) {
		return;
	}
	if (x >= seenot1->get_x() && x < seenot1->get_x() + seenot1_anim.get_width()
			&& y >= seenot1->get_y()-seenot1_anim.get_height() && y < seenot1->get_y()
			&& !should_start_biting) {
		should_start_biting = true;
	}
}

void DiddlSeenot::on_animation_loop_finished(double millis_left) {
	if (!active || seenot1 == 0 || seenot2 == 0 || seenot3 == 0 || fisch1 == 0 || fisch2 == 0) {
		return;
	}
	if (should_start_biting && !is_biting) {
		is_biting = true;
		seenot2->set_position(seenot1->get_x(),seenot2->get_y());
		fisch2->set_position(fisch1->get_x(),fisch2->get_y());
		update(millis_left);
	}else if (is_screaming && !main_interaction_done) {
		seenot3->set_position(seenot2->get_x(), seenot3->get_y());
		main_interaction_done = true;
		update_seenot(millis_left);
	} else {
		update_seenot(millis_left);
	}
}

void DiddlSeenot::on_fish_loop_finished(double millis_left) {
	if (!active || fisch2 == 0 || fisch3 == 0) {
		return;
	}
	fisch3->set_position(fisch2->get_x(), fisch3->get_y());
	fish_interaction_done = true;
	update_fish(millis_left);
}


// -----------------------------------------------------------------------------------------------------------

DiddlSeenotFishCallback::DiddlSeenotFishCallback() { this->seenot = 0; }
DiddlSeenotFishCallback::~DiddlSeenotFishCallback() { }
void DiddlSeenotFishCallback::update(double millis) { }
void DiddlSeenotFishCallback::draw() { }
void DiddlSeenotFishCallback::click(double x, double y){ }
void DiddlSeenotFishCallback::start() { }
void DiddlSeenotFishCallback::stop() { }
void DiddlSeenotFishCallback::mute() { }
void DiddlSeenotFishCallback::unmute() { }
void DiddlSeenotFishCallback::set_finished_callback(void (*callback)()) { }
void DiddlSeenotFishCallback::on_animation_loop_finished(double millis_left) {
	if (this->seenot != 0) { this->seenot->on_fish_loop_finished(millis_left); }
}
void DiddlSeenotFishCallback::set_seenot(DiddlSeenot* seenot) {
	this->seenot = seenot;
}
bool DiddlSeenotFishCallback::is_active() { return false; }


