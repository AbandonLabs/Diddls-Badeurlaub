#include <stdio.h>

#include "diddl_schwan.h"
#include "media.h"

DiddlSchwan::DiddlSchwan(double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume) {
	callback = 0;
	
	schwan_anim.load_from_files(DIDDL_SCHWAN_ANIMATION,70,23);
	schwan = new Sprite(&schwan_anim, -schwan_anim.get_width(), 600.0-44.0, 40, 0);	
	schwan->set_loop_callback(this);
	schwan_wink = 0;
	schwan_wink_anim.load_from_files(DIDDL_SCHWAN_WINK,70,23);
	schwan_wink = new Sprite(&schwan_wink_anim, -schwan_wink_anim.get_width(), 600.0-44, 0, 0);
	schwan_wink->set_loop_callback(this);
	
	blabla_buffer = AudioSource::loadBuffer(DIDDL_SCHWAN_BLABLA);
	blabla = new AudioSource(blabla_buffer, true);
	if (blabla != 0) {
		blabla->set_volume(scene_sound_volume);
	}
	hello_buffer = AudioSource::loadBuffer(DIDDL_SCHWAN_HALLO);
	hello = new AudioSource(hello_buffer);
	if (hello != 0) {
		hello->set_volume(click_sound_volume);
	}
	
	active = false;
	should_say_hello = false;
	is_saying_hello = false;
	time_until_hello_sound = -1.0;
}

bool DiddlSchwan::is_active() {
	return active;
}

DiddlSchwan::~DiddlSchwan() {
	if (blabla != 0) {
		blabla->stop();
		delete blabla;
		blabla = 0;
	}
	if (hello != 0) {
		hello->stop();
		delete hello;
		hello = 0;
	}
	if (schwan != 0) {
		delete schwan;
		schwan = 0;
	}
	if (schwan_wink != 0) {
		delete schwan_wink;
		schwan_wink = 0;
	}
}
	
void DiddlSchwan::update(double millis) {
	if (schwan == 0 || schwan_wink == 0 || !active)
		return;
	if (is_saying_hello) {
		schwan_wink->update(millis);
		if (time_until_hello_sound > 0.0) {
			time_until_hello_sound -= millis;
			if (time_until_hello_sound <= 0.0 && hello != 0) {
				hello->play();
			}
		}
	}else{
		time_until_hello_sound = -1.0;
		schwan->update(millis);
		if (schwan->get_x() >= 800.0) {
			this->stop();
			if (callback!=0) {
				callback();
			}
		}
	}
}

void DiddlSchwan::stop() {
	this->active = false;
	if (blabla != 0) {
		blabla->stop();
	}
	if (hello != 0) {
		hello->stop();
	}
}

void DiddlSchwan::draw() {
	if (schwan == 0 || schwan_wink == 0 || !active)
		return;
	if (is_saying_hello) {
		schwan_wink->draw();
	}else{
		schwan->draw();
	}
}

void DiddlSchwan::start() {
	if (schwan_wink == 0 || schwan == 0)
		return;
	schwan->set_position(-schwan_anim.get_width(), schwan->get_y());
	if (blabla != 0) {
		blabla->play();
	}
	schwan->set_anim_time(0.0);
	schwan_wink->set_anim_time(0.0);
	active = true;
	should_say_hello = false;
	is_saying_hello = false;
}

void DiddlSchwan::mute() {
	if (blabla != 0) {
		blabla->set_volume(0.0);
	}
	if (hello != 0) {
		hello->set_volume(0.0);
	}
}

void DiddlSchwan::unmute() {
	if (blabla != 0) {
		blabla->set_volume(get_scene_sound_volume());
	}
	if (hello != 0) {
		hello->set_volume(get_click_sound_volume());
	}
}

void DiddlSchwan::set_finished_callback(void (*callback)()) {
	this->callback = callback;
}

void DiddlSchwan::click(double x, double y) {
	if (!active || schwan == 0) {
		return;
	}
	if (x >= schwan->get_x() && x < schwan->get_x() + schwan_anim.get_width()
			&& y >= schwan->get_y()-schwan_anim.get_height() && y < schwan->get_y()
			&& !is_saying_hello) {
		should_say_hello = true;
	}
}

void DiddlSchwan::on_animation_loop_finished(double millis_left) {
	if (schwan_wink == 0 || schwan == 0)
		return;
	if (should_say_hello) {
		is_saying_hello = true;
		should_say_hello = false;
		schwan_wink->set_position(schwan->get_x(),schwan_wink->get_y());
		//schwan_wink->update(millis_left);
		if (hello != 0) {
			time_until_hello_sound = 70.0*8.0;
		}
	}else if (is_saying_hello) {
		is_saying_hello = false;
		should_say_hello = false;
		schwan->set_position(schwan_wink->get_x(),schwan->get_y());
		//schwan->update(millis_left);
		if (hello != 0) {
			time_until_hello_sound = -1.0;
			hello->stop();
		}
	}
	//printf("call.\n");
	update(millis_left);
}

