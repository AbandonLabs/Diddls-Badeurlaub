#include <stdio.h>

#include "diddl_liebesboot.h"
#include "media.h"

DiddlLiebesboot::DiddlLiebesboot(ALuint rudern_buffer, double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume) {
	callback = 0;
	
	boot_anim.load_from_files(DIDDL_LIEBESBOOT_ANIMATION,70,19);
	boot = new Sprite(&boot_anim, -boot_anim.get_width(), 600.0-120.0, 40, 0);	

	herz_anim.load_from_files(DIDDL_LIEBESBOOT_HERZ,70,25);
	herz = new Sprite(&herz_anim, -herz_anim.get_width()+145.0, 600.0-95.0, 0, 70.0);
	herz->set_loop_callback(this);
	
	rowing = new AudioSource(rudern_buffer, true);
	if (rowing != 0) {
		rowing->set_volume(scene_sound_volume);
	}
	achja_buffer = AudioSource::loadBuffer(DIDDL_LIEBESBOOT_ACHJA);
	achja = new AudioSource(achja_buffer);
	if (achja != 0) {
		achja->set_volume(click_sound_volume);
	}
	
	active = false;
	heart_active = false;
}

bool DiddlLiebesboot::is_active() {
	return active;
}

DiddlLiebesboot::~DiddlLiebesboot() {
	if (rowing != 0) {
		rowing->stop();
		delete rowing;
		rowing = 0;
	}
	if (achja != 0) {
		achja->stop();
		delete achja;
		achja = 0;
	}
	if (boot != 0) {
		delete boot;
		boot = 0;
	}
	if (herz != 0) {
		delete herz;
		herz = 0;
	}
}
	
void DiddlLiebesboot::update(double millis) {
	if (boot == 0 || herz == 0 || !active)
		return;
	if (heart_active) {
		herz->update(millis);
	}
	boot->update(millis);
	if (boot->get_x() >= 800.0) {
		this->stop();
		if (callback!=0) {
			callback();
		}
	}
}

void DiddlLiebesboot::stop() {
	this->active = false;
	if (rowing != 0) {
		rowing->stop();
	}
	if (achja != 0) {
		achja->stop();
	}
}

void DiddlLiebesboot::draw() {
	if (boot == 0 || herz == 0 || !active)
		return;
	boot->draw();
	if (heart_active) {
		herz->draw();
	}
}

void DiddlLiebesboot::start() {
	if (boot == 0 || herz == 0)
		return;
	boot->set_position(-boot_anim.get_width(), boot->get_y());
	if (rowing != 0) {
		rowing->play();
	}
	boot->set_anim_time(0.0);
	herz->set_anim_time(0.0);
	active = true;
	heart_active = false;
}

void DiddlLiebesboot::mute() {
	if (rowing != 0) {
		rowing->set_volume(0.0);
	}
	if (achja != 0) {
		achja->set_volume(0.0);
	}
}

void DiddlLiebesboot::unmute() {
	if (rowing != 0) {
		rowing->set_volume(get_scene_sound_volume());
	}
	if (achja != 0) {
		achja->set_volume(get_click_sound_volume());
	}
}

void DiddlLiebesboot::set_finished_callback(void (*callback)()) {
	this->callback = callback;
}

void DiddlLiebesboot::click(double x, double y) {
	if (!active || boot == 0) {
		return;
	}
	if (x >= boot->get_x() && x < boot->get_x() + boot_anim.get_width()
			&& y >= boot->get_y()-boot_anim.get_height() && y < boot->get_y()
			&& !heart_active) {
		herz->set_position(boot->get_x()+145.0, 600.0-95.0);
		herz->set_anim_time(0.0);
		if (achja != 0) {
			achja->play();
		}
		heart_active = true;
	}
}

void DiddlLiebesboot::on_animation_loop_finished(double millis_left) {
	if (herz == 0)
		return;
	heart_active = false;
}

