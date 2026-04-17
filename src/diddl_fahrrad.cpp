#include <stdio.h>
#include <stdlib.h>

#include "diddl_fahrrad.h"
#include "media.h"

DiddlFahrrad::DiddlFahrrad(ALuint atmen_buffer, MiniBubbleManager* mini_bubbles, double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume) {
	callback = 0;
	
	ride_anim.load_from_files(DIDDL_FAHRRAD_RIDE,70,19);
	ride = new Sprite(&ride_anim, 800.0, 600.0-360.0, -50.0, 0.0);
	
	turn_anim.load_from_files(DIDDL_FAHRRAD_TURN,70,4);
	turn = new Sprite(&turn_anim, 800.0, 600.0-360.0, 0.0, 0.0);
	turn->set_loop_callback(this);

	breathing = new AudioSource(atmen_buffer, true);
	if (breathing != 0) {
		breathing->set_volume(scene_sound_volume);
	}
	squeak_buffer = AudioSource::loadBuffer(DIDDL_FAHRRAD_QUIETSCHEN);
	squeak = new AudioSource(squeak_buffer, true);
	if (squeak != 0) {
		squeak->set_volume(scene_sound_volume);
	}
	turn_sound_buffer = AudioSource::loadBuffer(DIDDL_FAHRRAD_WENDEN);
	turn_sound = new AudioSource(turn_sound_buffer);
	if (turn_sound != 0) {
		turn_sound->set_volume(click_sound_volume);
	}
	
	this->mini_bubbles = mini_bubbles;
	
	active = false;
	turning = false;
	left_to_right = false;
	time_until_mini_bubble = 1500.0;
}

bool DiddlFahrrad::is_active() {
	return active;
}

DiddlFahrrad::~DiddlFahrrad() {
	if (breathing != 0) {
		breathing->stop();
		delete breathing;
		breathing = 0;
	}
	if (squeak != 0) {
		squeak->stop();
		delete squeak;
		squeak = 0;
	}
	if (turn_sound != 0) {
		turn_sound->stop();
		delete turn_sound;
		turn_sound = 0;
	}
	if (ride != 0) {
		delete ride;
		ride = 0;
	}
	if (turn != 0) {
		delete turn;
		turn = 0;
	}
}
	
void DiddlFahrrad::update(double millis) {
	if (ride == 0 || turn == 0 || !active)
		return;
	time_until_mini_bubble -= millis;
	bool create_miniblase = false;
	if (time_until_mini_bubble <= 0.0) {
		time_until_mini_bubble += 1500.0;
		create_miniblase = true;
	}
	if (turning) {
		turn->update(millis);
		if (create_miniblase && this->mini_bubbles != 0) {
			this->mini_bubbles->add_bubble(turn->get_x()+130.0,turn->get_y()-40.0,5.0-(rand()%11));
		}
	}else{
		ride->update(millis);
		if (create_miniblase && this->mini_bubbles != 0) {
			this->mini_bubbles->add_bubble(ride->get_x()+130.0,ride->get_y()-40.0,(25.0+(rand()%6))*(left_to_right?-1.0:1.0));
		}
		if ((ride->get_x() <= -ride_anim.get_width() && !left_to_right)
				|| (ride->get_x() >= 800.0 && left_to_right)) {
			this->stop();
			if (callback!=0) {
				callback();
			}
		}
	}
}

void DiddlFahrrad::stop() {
	this->active = false;
	if (breathing != 0) {
		breathing->stop();
	}
	if (squeak != 0) {
		squeak->stop();
	}
	if (turn_sound != 0) {
		turn_sound->stop();
	}
}

void DiddlFahrrad::draw() {
	if (ride == 0 || !active)
		return;
	if (turning) {
		turn->draw();
	}else{
		ride->draw();
	}
}

void DiddlFahrrad::start() {
	if (ride == 0 || turn == 0)
		return;
	left_to_right = ((rand()%2)==0);
	ride->set_position((left_to_right?-ride_anim.get_width():800.0), ride->get_y());
	ride->set_speed((left_to_right?50.0:-50.0), 0.0);
	ride->set_anim_time(0.0);
	turn->set_anim_time(0.0);
	ride->set_mirrored(left_to_right);
	turn->set_mirrored(left_to_right);
	turning = false;
	if (breathing != 0) {
		breathing->play();
	}
	if (squeak != 0) {
		squeak->play();
	}
	active = true;
	time_until_mini_bubble = 1500.0;
}

void DiddlFahrrad::mute() {
	if (breathing != 0) {
		breathing->set_volume(0.0);
	}
	if (squeak != 0) {
		squeak->set_volume(0.0);
	}
	if (turn_sound != 0) {
		turn_sound->set_volume(0.0);
	}
}

void DiddlFahrrad::unmute() {
	if (breathing != 0) {
		breathing->set_volume(get_scene_sound_volume());
	}
	if (squeak != 0) {
		squeak->set_volume(get_scene_sound_volume());
	}
	if (turn_sound != 0) {
		turn_sound->set_volume(get_click_sound_volume());
	}
}

void DiddlFahrrad::set_finished_callback(void (*callback)()) {
	this->callback = callback;
}

void DiddlFahrrad::click(double x, double y) {
	if (!active || ride == 0) {
		return;
	}
	if (x >= ride->get_x() && x < ride->get_x() + ride_anim.get_width()
			&& y >= ride->get_y()-ride_anim.get_height() && y < ride->get_y()
			&& !turning) {
		turn->set_position(ride->get_x(), turn->get_y());
		turning = true;
		ride->set_anim_time(0.0);
		if (turn_sound != 0) {
			turn_sound->play();
		}
	}
}

void DiddlFahrrad::on_animation_loop_finished(double millis_left) {
	left_to_right = !left_to_right;
	ride->set_mirrored(left_to_right);
	turn->set_mirrored(left_to_right);
	ride->set_position(turn->get_x(), ride->get_y());
	ride->set_speed((left_to_right?50.0:-50.0), 0.0);
	turning = false;
	update(millis_left);
}

