#include <stdio.h>
#include <stdlib.h>

#include "diddl_uboot.h"
#include "media.h"

DiddlUBoot::DiddlUBoot(ALuint rudern_buffer, ALuint atmen_buffer, MiniBubbleManager* mini_bubbles, double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume) {
	callback = 0;
	
	uboot_anim.load_from_files(DIDDL_UBOOT_ANIMATION,70,19);
	uboot = new Sprite(&uboot_anim, -uboot_anim.get_width(), 600.0-244.0, 40, 0);	
	uboot->set_loop_callback(this);
	uboot_wink = 0;
	uboot_wink_anim.load_from_files(DIDDL_UBOOT_WINK,70,30);
	uboot_wink = new Sprite(&uboot_wink_anim, -uboot_wink_anim.get_width(), 600.0-244, 40, 0);
	uboot_wink->set_loop_callback(this);
	
	breathing = new AudioSource(atmen_buffer, true);
	if (breathing != 0) {
		breathing->set_volume(scene_sound_volume);
	}
	rowing = new AudioSource(rudern_buffer, true);
	if (rowing != 0) {
		rowing->set_volume(scene_sound_volume);
	}
	hello_buffer = AudioSource::loadBuffer(DIDDL_UBOOT_VERDUTZT);
	hello = new AudioSource(hello_buffer);
	if (hello != 0) {
		hello->set_volume(click_sound_volume);
	}
	
	this->mini_bubbles = mini_bubbles;
	
	active = false;
	should_say_hello = false;
	is_saying_hello = false;
	time_until_hello_sound = -1.0;
	time_until_mini_bubble = 1500.0;
}

bool DiddlUBoot::is_active() {
	return active;
}

DiddlUBoot::~DiddlUBoot() {
	if (breathing != 0) {
		breathing->stop();
		delete breathing;
		breathing = 0;
	}
	if (rowing != 0) {
		rowing->stop();
		delete rowing;
		rowing = 0;
	}
	if (hello != 0) {
		hello->stop();
		delete hello;
		hello = 0;
	}
	if (uboot != 0) {
		delete uboot;
		uboot = 0;
	}
	if (uboot_wink != 0) {
		delete uboot_wink;
		uboot_wink = 0;
	}
}
	
void DiddlUBoot::update(double millis) {
	if (uboot == 0 || uboot_wink == 0 || !active)
		return;
	bool finished = false;
	time_until_mini_bubble -= millis;
	bool create_miniblase = false;
	if (time_until_mini_bubble <= 0.0) {
		time_until_mini_bubble += 1500.0;
		create_miniblase = true;
	}
	if (is_saying_hello) {
		uboot_wink->update(millis);
		if (create_miniblase && this->mini_bubbles != 0) {
			this->mini_bubbles->add_bubble(uboot_wink->get_x()+180.0,uboot_wink->get_y()-55.0,-25.0-(rand()%6));
		}
		if (time_until_hello_sound > 0.0) {
			time_until_hello_sound -= millis;
			if (time_until_hello_sound <= 0.0 && hello != 0) {
				hello->play();
			}
		}
		if (uboot_wink->get_x() >= 800.0) {
			finished = true;
		}
	}else{
		time_until_hello_sound = -1.0;
		uboot->update(millis);
		if (create_miniblase && this->mini_bubbles != 0) {
			this->mini_bubbles->add_bubble(uboot->get_x()+180.0,uboot->get_y()-55.0,-25.0-(rand()%6));
		}
		if (uboot->get_x() >= 800.0) {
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


void DiddlUBoot::stop() {
	this->active = false;
	if (breathing != 0) {
		breathing->stop();
	}
	if (rowing != 0) {
		rowing->stop();
	}
	if (hello != 0) {
		hello->stop();
	}
}

void DiddlUBoot::draw() {
	if (uboot == 0 || uboot_wink == 0 || !active)
		return;
	if (is_saying_hello) {
		uboot_wink->draw();
	}else{
		uboot->draw();
	}
}

void DiddlUBoot::start() {
	if (uboot_wink == 0 || uboot == 0)
		return;
	uboot->set_position(-uboot_anim.get_width(), uboot->get_y());
	if (breathing != 0) {
		breathing->play();
	}
	if (rowing != 0) {
		rowing->play();
	}
	uboot->set_anim_time(0.0);
	uboot_wink->set_anim_time(0.0);
	active = true;
	should_say_hello = false;
	is_saying_hello = false;
	time_until_hello_sound = -1.0;
	time_until_mini_bubble = 1500.0;
}

void DiddlUBoot::mute() {
	if (breathing != 0) {
		breathing->set_volume(0.0);
	}
	if (rowing != 0) {
		rowing->set_volume(0.0);
	}
	if (hello != 0) {
		hello->set_volume(0.0);
	}
}

void DiddlUBoot::unmute() {
	if (breathing != 0) {
		breathing->set_volume(get_scene_sound_volume());
	}
	if (rowing != 0) {
		rowing->set_volume(get_scene_sound_volume());
	}
	if (hello != 0) {
		hello->set_volume(get_click_sound_volume());
	}
}

void DiddlUBoot::set_finished_callback(void (*callback)()) {
	this->callback = callback;
}

void DiddlUBoot::click(double x, double y) {
	if (!active || uboot == 0) {
		return;
	}
	if (x >= uboot->get_x() && x < uboot->get_x() + uboot_anim.get_width()
			&& y >= uboot->get_y()-uboot_anim.get_height() && y < uboot->get_y()
			&& !is_saying_hello) {
		should_say_hello = true;
	}
}

void DiddlUBoot::on_animation_loop_finished(double millis_left) {
	if (uboot_wink == 0 || uboot == 0)
		return;
	if (should_say_hello) {
		is_saying_hello = true;
		should_say_hello = false;
		uboot_wink->set_position(uboot->get_x(),uboot_wink->get_y());
		//schwan_wink->update(millis_left);
		if (hello != 0) {
			time_until_hello_sound = 70.0*6.0;
		}
	}else if (is_saying_hello) {
		is_saying_hello = false;
		should_say_hello = false;
		uboot->set_position(uboot_wink->get_x(),uboot->get_y());
		//schwan->update(millis_left);
		if (hello != 0) {
			time_until_hello_sound = -1.0;
			//hello->stop();
		}
	}
	//printf("call.\n");
	update(millis_left);
}

