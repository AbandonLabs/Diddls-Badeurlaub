#include <stdio.h>
#include <stdlib.h>

#include "diddl_luftblase.h"
#include "media.h"

//y-Bereich: 600.0-230.0 -- 600.0-390.0

DiddlLuftblase::DiddlLuftblase(double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume) {
	callback = 0;
	
	blase_anim.load_from_files(DIDDL_LUFTBLASE_ANIMATION,70,18);
	blase = new Sprite(&blase_anim, 800.0, 600.0-390.0, -40.0, 45.0);	

	/*atmen_buffer = AudioSource::loadBuffer("media/kreiselblase.wav");
	atmen = new AudioSource(atmen_buffer, true);
	if (atmen != 0) {
		atmen->set_volume(scene_sound_volume);
	}*/
	
	jippie_buffer = AudioSource::loadBuffer(DIDDL_LUFTBLASE_SPEEDUP);
	jippie = new AudioSource(jippie_buffer);
	if (jippie != 0) {
		jippie->set_volume(click_sound_volume);
	}
	
	active = false;
	got_speed_up = false;
	moving_up = true;
	left_to_right = false;
}

bool DiddlLuftblase::is_active() {
	return active;
}

DiddlLuftblase::~DiddlLuftblase() {
/*	if (atmen != 0) {
		atmen->stop();
		delete atmen;
		atmen = 0;
	}*/
	if (jippie != 0) {
		jippie->stop();
		delete jippie;
		jippie = 0;
	}
	if (blase != 0) {
		delete blase;
		blase = 0;
	}
}
	
void DiddlLuftblase::update(double millis) {
	if (blase == 0 || !active)
		return;
	blase->update(millis*(got_speed_up?3.0:1.0));
	if ((blase->get_x() <= -blase_anim.get_width() && !left_to_right)
			|| (blase->get_x() >= 800.0 && left_to_right)) {
		this->stop();
		if (callback!=0) {
			callback();
		}
	}
	bool change = false;
	do {
		change = false;
		if (blase->get_y() > 600.0-230.0) {
			change = true;
			blase->set_position(blase->get_x(), 2*600.0-2*230.0-blase->get_y());
			blase->set_speed((left_to_right?40.0:-40.0), -45.0);
			moving_up = false;
		}
		if (blase->get_y() < 600.0-390.0) {
			change = true;
			blase->set_position(blase->get_x(), 2*600.0-2*390.0-blase->get_y());
			blase->set_speed((left_to_right?40.0:-40.0), 45.0);
			moving_up = true;
		}
	}while (change);
	// -- 600.0-390.0
}

void DiddlLuftblase::stop() {
	this->active = false;
/*	if (atmen != 0) {
		atmen->stop();
	}*/
	if (jippie != 0) {
		jippie->stop();
	}
}

void DiddlLuftblase::draw() {
	if (blase == 0 || !active)
		return;
	blase->draw();
}

void DiddlLuftblase::start() {
	if (blase == 0)
		return;
	left_to_right = ((rand()%2)==0);
	blase->set_position((left_to_right?-blase_anim.get_width():800.0), 600.0-390.0);
	blase->set_speed((left_to_right?40.0:-40.0), 45.0);
	blase->set_anim_time(0.0);
	active = true;
	moving_up = true;
	got_speed_up = false;
/*	if (atmen != 0) {
		atmen->play();
	}*/
}

void DiddlLuftblase::mute() {
/*	if (atmen != 0) {
		atmen->set_volume(0.0);
	}*/
	if (jippie != 0) {
		jippie->set_volume(0.0);
	}
}

void DiddlLuftblase::unmute() {
/*	if (atmen != 0) {
		atmen->set_volume(get_scene_sound_volume());
	}*/
	if (jippie != 0) {
		jippie->set_volume(get_click_sound_volume());
	}
}

void DiddlLuftblase::set_finished_callback(void (*callback)()) {
	this->callback = callback;
}

void DiddlLuftblase::click(double x, double y) {
	if (!active || blase == 0) {
		return;
	}
	if (x >= blase->get_x() && x < blase->get_x() + blase_anim.get_width()
			&& y >= blase->get_y()-blase_anim.get_height() && y < blase->get_y()
			&& !got_speed_up) {
		got_speed_up = true;
		if (jippie != 0) {
			jippie->play();
		}
		blase->set_anim_time(blase->get_anim_time()*5.0/10.0);
	}
}

void DiddlLuftblase::on_animation_loop_finished(double millis_left) {
	update(millis_left);
}

