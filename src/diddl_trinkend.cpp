#include <stdio.h>

#include "diddl_trinkend.h"
#include "media.h"

DiddlTrinkend::DiddlTrinkend(double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume) {
	callback = 0;
	
	trink_anim.load_from_files(DIDDL_TRINKEND_ANIMATION,70,23);
	trink = new Sprite(&trink_anim, -trink_anim.get_width(), 600.0-145.0, 50, 0);	
	trink->set_loop_callback(this);
	trink_wink = 0;
	trink_wink_anim.load_from_files(DIDDL_TRINKEND_WINK,70,23);
	trink_wink = new Sprite(&trink_wink_anim, -trink_wink_anim.get_width(), 600.0-145, 50, 0);
	trink_wink->set_loop_callback(this);
	
	schluerf_buffer = AudioSource::loadBuffer(DIDDL_TRINKEND_SCHLUERFEN);
	schluerf = new AudioSource(schluerf_buffer, true);
	if (schluerf != 0) {
		schluerf->set_volume(scene_sound_volume);
	}
	hello_buffer = AudioSource::loadBuffer(DIDDL_TRINKEND_HALLO);
	hello = new AudioSource(hello_buffer);
	if (hello != 0) {
		hello->set_volume(click_sound_volume);
	}
	
	active = false;
	should_say_hello = false;
	is_saying_hello = false;
	time_until_hello_sound = -1.0;
}

bool DiddlTrinkend::is_active() {
	return active;
}

DiddlTrinkend::~DiddlTrinkend() {
	if (schluerf != 0) {
		schluerf->stop();
		delete schluerf;
		schluerf = 0;
	}
	if (hello != 0) {
		hello->stop();
		delete hello;
		hello = 0;
	}
	if (trink != 0) {
		delete trink;
		trink = 0;
	}
	if (trink_wink != 0) {
		delete trink_wink;
		trink_wink = 0;
	}
}
	
void DiddlTrinkend::update(double millis) {
	if (trink == 0 || trink_wink == 0 || !active)
		return;
	bool finished = false;
	if (is_saying_hello) {
		trink_wink->update(millis);
		if (time_until_hello_sound > 0.0) {
			time_until_hello_sound -= millis;
			if (time_until_hello_sound <= 0.0 && hello != 0) {
				hello->play();
			}
		}
		if (trink_wink->get_x() >= 800.0) {
			finished = true;
		}
	}else{
		time_until_hello_sound = -1.0;
		trink->update(millis);
		if (trink->get_x() >= 800.0) {
			finished = true;
		}
	}
	if (finished) {
		this->stop();
		if (callback!=0) {
			callback();
		}
	}
}


void DiddlTrinkend::stop() {
	this->active = false;
	if (schluerf != 0) {
		schluerf->stop();
	}
	if (hello != 0) {
		hello->stop();
	}
}

void DiddlTrinkend::draw() {
	if (trink == 0 || trink_wink == 0 || !active)
		return;
	if (is_saying_hello) {
		trink_wink->draw();
	}else{
		trink->draw();
	}
}

void DiddlTrinkend::start() {
	if (trink_wink == 0 || trink == 0)
		return;
	trink->set_position(-trink_anim.get_width(), trink->get_y());
	if (schluerf != 0) {
		schluerf->play();
	}
	trink->set_anim_time(0.0);
	trink_wink->set_anim_time(0.0);
	active = true;
	should_say_hello = false;
	is_saying_hello = false;
}

void DiddlTrinkend::mute() {
	if (schluerf != 0) {
		schluerf->set_volume(0.0);
	}
	if (hello != 0) {
		hello->set_volume(0.0);
	}
}

void DiddlTrinkend::unmute() {
	if (schluerf != 0) {
		schluerf->set_volume(get_scene_sound_volume());
	}
	if (hello != 0) {
		hello->set_volume(get_click_sound_volume());
	}
}

void DiddlTrinkend::set_finished_callback(void (*callback)()) {
	this->callback = callback;
}

void DiddlTrinkend::click(double x, double y) {
	if (!active || trink == 0) {
		return;
	}
	if (x >= trink->get_x() && x < trink->get_x() + trink_anim.get_width()
			&& y >= trink->get_y()-trink_anim.get_height() && y < trink->get_y()
			&& !is_saying_hello) {
		should_say_hello = true;
	}
}

void DiddlTrinkend::on_animation_loop_finished(double millis_left) {
	if (trink_wink == 0 || trink == 0)
		return;
	if (should_say_hello) {
		is_saying_hello = true;
		should_say_hello = false;
		trink_wink->set_position(trink->get_x(),trink_wink->get_y());
		//schwan_wink->update(millis_left);
		if (hello != 0) {
			time_until_hello_sound = 70.0*2.0;
		}
	}else if (is_saying_hello) {
		is_saying_hello = false;
		should_say_hello = false;
		trink->set_position(trink_wink->get_x(),trink->get_y());
		//schwan->update(millis_left);
		if (hello != 0) {
			time_until_hello_sound = -1.0;
			//hello->stop();
		}
	}
	//printf("call.\n");
	update(millis_left);
}

