#include <stdio.h>

#include "diddl_palmenboot.h"
#include "media.h"

DiddlPalmenboot::DiddlPalmenboot(double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume) {
	callback = 0;
	
	boot_anim.load_from_files(DIDDL_PALMENBOOT_BOOT,70,15);
	boot = new Sprite(&boot_anim, -boot_anim.get_width(), 600.0-80.0, 70, 0);	
	fische_anim.load_from_files(DIDDL_PALMENBOOT_FISCHE,70,29);
	fische = new Sprite(&fische_anim, -fische_anim.get_width()-boot_anim.get_width()+70.0, 600.0-200.0, 70, 0);
	
	achja_buffer = AudioSource::loadBuffer(DIDDL_PALMENBOOT_ACHJA);
	achja = new AudioSource(achja_buffer);
	if (achja != 0) {
		achja->set_volume(click_sound_volume);
	}

	active = false;
}

bool DiddlPalmenboot::is_active() {
	return active;
}

DiddlPalmenboot::~DiddlPalmenboot() {
	if (achja != 0) {
		achja->stop();
		delete achja;
		achja = 0;
	}
	if (boot != 0) {
		delete boot;
		boot = 0;
	}
	if (fische != 0) {
		delete fische;
		fische = 0;
	}
}
	
void DiddlPalmenboot::update(double millis) {
	if (boot == 0 || fische == 0 || !active)
		return;

	boot->update(millis);
	fische->update(millis);

	if (fische->get_x() >= 800.0) {
		this->stop();
		if (callback!=0) {
			callback();
		}
	}
}

void DiddlPalmenboot::stop() {
	this->active = false;
	if (achja != 0) {
		achja->stop();
	}
}
		

void DiddlPalmenboot::draw() {
	if (boot == 0 || fische == 0 || !active)
		return;
	boot->draw();
	fische->draw();
}

void DiddlPalmenboot::start() {
	if (boot == 0 || fische == 0)
		return;
	boot->set_position(-boot_anim.get_width(), boot->get_y());
	fische->set_position(-fische_anim.get_width()-boot_anim.get_width()+70.0, fische->get_y());
	boot->set_anim_time(0.0);
	fische->set_anim_time(0.0);
	active = true;
}

void DiddlPalmenboot::mute() {
	if (achja != 0) {
		achja->set_volume(0.0);
	}
}

void DiddlPalmenboot::unmute() {
	if (achja != 0) {
		achja->set_volume(get_click_sound_volume());
	}
}

void DiddlPalmenboot::set_finished_callback(void (*callback)()) {
	this->callback = callback;
}

void DiddlPalmenboot::click(double x, double y) {
	if (!active || boot == 0) {
		return;
	}
	if (x >= boot->get_x() && x < boot->get_x() + boot_anim.get_width()
			&& y >= boot->get_y()-boot_anim.get_height() && y < boot->get_y()) {
		if (achja != 0) {
			if (!achja->is_playing()) {
				achja->play();
			}
		}
	}
}

void DiddlPalmenboot::on_animation_loop_finished(double millis_left) {
	update(millis_left);
}

