#include <stdio.h>

#include "diddl_delphinboot.h"
#include "media.h"

DiddlDelphinboot::DiddlDelphinboot(ALuint summen_buffer, double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume), dolphin_escape(scene_sound_volume, click_sound_volume) {
	callback = 0;

	delphin_anim.load_from_files(DIDDL_DELPHINBOOT_ANIMATION,70,25);
	delphin = new Sprite(&delphin_anim, -delphin_anim.get_width(), 600.0-140.0, 80.0, 0.0);	
	delphin->set_loop_callback(this);

	seilreisst_anim.load_from_files(DIDDL_DELPHINBOOT_BOOT_SEIL_REISST,70,25);
	seilreisst = new Sprite(&seilreisst_anim, -seilreisst_anim.get_width(), 600.0-140.0, 80.0, 0.0);
	seilreisst_x_speed = 80.0;
	// x-speed: start with 80.0, dann: bremsen!
	seilreisst->set_loop_callback(this);

	fischekommen_anim.load_from_files(DIDDL_DELPHINBOOT_BOOT_FISCHE_ERSCHEINEN,70,29);
	fischekommen = new Sprite(&fischekommen_anim, -fischekommen_anim.get_width()-21, 600.0-140.0, 0.0, 0.0);	
	fischekommen->set_loop_callback(this);
	
	fischboot_anim.load_from_files(DIDDL_DELPHINBOOT_BOOT_MIT_FISCHANTRIEB,70,29);
	fischboot = new Sprite(&fischboot_anim, -fischboot_anim.get_width()-21, 600.0-140.0, 40.0, 0.0);	

	humming = new AudioSource(summen_buffer, true);
	if (humming != 0) {
		humming->set_volume(scene_sound_volume);
	}
	doing_buffer = AudioSource::loadBuffer(DIDDL_DELPHINBOOT_DOING);
	doing = new AudioSource(doing_buffer);
	if (doing != 0) {
		doing->set_volume(click_sound_volume);
	}
	auweia_buffer = AudioSource::loadBuffer(DIDDL_DELPHINBOOT_AUWEIA);
	auweia = new AudioSource(auweia_buffer);
	if (auweia != 0) {
		auweia->set_volume(click_sound_volume);
	}
	upsala_buffer = AudioSource::loadBuffer(DIDDL_DELPHINBOOT_UPSALA);
	upsala = new AudioSource(upsala_buffer);
	if (upsala != 0) {
		upsala->set_volume(click_sound_volume);
	}
	eieiei_buffer = AudioSource::loadBuffer(DIDDL_DELPHINBOOT_EIEIEI);
	eieiei = new AudioSource(eieiei_buffer, true);
	if (eieiei != 0) {
		eieiei->set_volume(scene_sound_volume);
	}
	
	active = false;
	wait_for_fish = -1.0;
	rope_should_rip = false;
	rope_ripping = false;
	fish_appearing = false;
	main_interaction_done = false;
}

bool DiddlDelphinboot::is_active() {
	return active;
}

DiddlDelphinboot::~DiddlDelphinboot() {
	if (humming != 0) {
		humming->stop();
		delete humming;
		humming = 0;
	}
	if (doing != 0) {
		doing->stop();
		delete doing;
		doing = 0;
	}
	if (auweia != 0) {
		auweia->stop();
		delete auweia;
		auweia = 0;
	}
	if (upsala != 0) {
		upsala->stop();
		delete upsala;
		upsala = 0;
	}
	if (eieiei != 0) {
		eieiei->stop();
		delete eieiei;
		eieiei = 0;
	}
	if (delphin != 0) {
		delete delphin;
		delphin = 0;
	}
	if (seilreisst != 0) {
		delete seilreisst;
		seilreisst = 0;
	}
	if (fischekommen != 0) {
		delete fischekommen;
		fischekommen = 0;
	}
	if (fischboot != 0) {
		delete fischboot;
		fischboot = 0;
	}
}

void DiddlDelphinboot::update(double millis) {
	dolphin_escape.update(millis);
	if (delphin == 0 || seilreisst == 0 || fischekommen == 0 || fischboot == 0 || !active) {
		return;
	}
	bool finished = false;
	if (!rope_ripping) {
		delphin->update(millis);
		if (delphin->get_x() >= 800.0) {
			finished = true;
		}
	}else if (!fish_appearing) {
		if (wait_for_fish > -1.0) {
			wait_for_fish -= millis;
			if (wait_for_fish < 0.0) {
				fischekommen->set_position(seilreisst->get_x()-81, fischekommen->get_y());
				if (upsala != 0) {
					upsala->play();
				}
				fish_appearing = true;
				wait_for_fish = -1.0;
				update(-wait_for_fish);
			}
			return;
		}
		if (seilreisst->get_x() <= 800.0) {
			// x-speed: bis auf 0.0 abbremsen!
			double old_speed = seilreisst_x_speed;
			double new_speed = old_speed - millis*8.0/100.0;
			if (new_speed < 0.0) {
				new_speed = 0.0;
			}
			double update_animation_speed = old_speed - millis*4.0/100.0;
			if (update_animation_speed < 0.0) {
				double millis_to_nullpoint = old_speed * 100.0 / 4.0;
				update_animation_speed = (old_speed / 2.0) * (millis_to_nullpoint / millis);
			}
			seilreisst->set_speed(update_animation_speed, 0.0);
			seilreisst->update(millis);
			seilreisst->set_speed(new_speed, 0.0);
			seilreisst_x_speed = new_speed;
		}
		if (seilreisst->get_x() >= 800.0 && !dolphin_escape.is_active()) {
			finished = true;
		}
	}else if (!main_interaction_done) {
		if (fischekommen->get_x() <= 800.0) {
			fischekommen->update(millis);
		}
		if (fischekommen->get_x() >= 800.0 && !dolphin_escape.is_active()) {
			finished = true;
		}
	}else{
		if (fischboot->get_x() <= 800.0) {
			fischboot->update(millis);
			if (fischboot->get_x() >= 800.0) {
				if (eieiei != 0) {
					eieiei->stop(); // abweichung vom original; im original heult diddl, bis diddl UND das boot weg sind
				}
			}
		}
		if (fischboot->get_x() >= 800.0 && !dolphin_escape.is_active()) {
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

void DiddlDelphinboot::stop() {
	this->active = false;
	if (humming != 0) {
		humming->stop();
	}
	if (doing != 0) {
		doing->stop();
	}
	if (auweia != 0) {
		auweia->stop();
	}
	if (upsala != 0) {
		upsala->stop();
	}
	if (eieiei != 0) {
		eieiei->stop();
	}
	dolphin_escape.stop();
}

void DiddlDelphinboot::draw() {
	if (delphin == 0 || seilreisst == 0 || fischekommen == 0 || fischboot == 0 || !active) {
		return;
	}
	if (!rope_ripping) {
		delphin->draw();
	}else if (!fish_appearing) {
		seilreisst->draw();
		dolphin_escape.draw();
	}else if (!main_interaction_done) {
		fischekommen->draw();
		dolphin_escape.draw();
	}else{
		fischboot->draw();
		dolphin_escape.draw();
	}
}

void DiddlDelphinboot::start() {
	if (delphin == 0 || seilreisst == 0 || fischekommen == 0 || fischboot == 0) {
		return;
	}
	delphin->set_position(-delphin_anim.get_width(), delphin->get_y());
	if (humming != 0) {
		humming->play();
	}
	seilreisst->set_speed(80.0,0.0);
	seilreisst_x_speed = 80.0;
	delphin->set_anim_time(0.0);
	seilreisst->set_anim_time(0.0);
	fischekommen->set_anim_time(0.0);
	fischboot->set_anim_time(0.0);
	active = true;
	wait_for_fish = -1.0;
	rope_should_rip = false;
	rope_ripping = false;
	fish_appearing = false;
	main_interaction_done = false;
}

void DiddlDelphinboot::mute() {
	if (humming != 0) {
		humming->set_volume(0.0);
	}
	if (doing != 0) {
		doing->set_volume(0.0);
	}
	if (auweia != 0) {
		auweia->set_volume(0.0);
	}
	if (upsala != 0) {
		upsala->set_volume(0.0);
	}
	if (eieiei != 0) {
		eieiei->set_volume(0.0);
	}
	dolphin_escape.mute();
}

void DiddlDelphinboot::unmute() {
	if (humming != 0) {
		humming->set_volume(get_scene_sound_volume());
	}
	if (doing != 0) {
		doing->set_volume(get_click_sound_volume());
	}
	if (auweia != 0) {
		auweia->set_volume(get_click_sound_volume());
	}
	if (upsala != 0) {
		upsala->set_volume(get_click_sound_volume());
	}
	if (eieiei != 0) {
		eieiei->set_volume(get_scene_sound_volume());
	}
	dolphin_escape.unmute();
}

void DiddlDelphinboot::set_finished_callback(void (*callback)()) {
	this->callback = callback;
}

void DiddlDelphinboot::click(double x, double y) {
	if (!active || delphin == 0) {
		return;
	}
	if (x >= delphin->get_x() && x < delphin->get_x() + delphin_anim.get_width()
			&& y >= delphin->get_y()-delphin_anim.get_height() && y < delphin->get_y()
			&& !rope_should_rip) {
		rope_should_rip = true;
	}
}

void DiddlDelphinboot::on_animation_loop_finished(double millis_left) {
	if (delphin == 0 || seilreisst == 0 || fischekommen == 0 || fischboot == 0 || !active) {
		return;
	}
	if (rope_should_rip && !rope_ripping) {
		dolphin_escape.start(delphin->get_x());
		seilreisst->set_position(delphin->get_x(),seilreisst->get_y());
		if (humming != 0) {
			humming->stop();
		}
		if (auweia != 0) {
			auweia->play();
		}
		if (doing != 0) {
			doing->play();
		}
		rope_ripping = true;
	}else if (rope_ripping && !fish_appearing) {
		wait_for_fish = 1000.0 - millis_left;
		seilreisst->set_anim_time(24.5*70.0);
		if (wait_for_fish < 0.0) {
			fischekommen->set_position(seilreisst->get_x()-81, fischekommen->get_y());
			if (upsala != 0) {
				upsala->play();
			}
			fish_appearing = true;
			millis_left -= 1000.0;
			wait_for_fish = -1.0;
		}else{
			return;
		}
	}else if (fish_appearing && !main_interaction_done) {
		fischboot->set_position(fischekommen->get_x(), fischboot->get_y());
		if (eieiei != 0) {
			eieiei->play();
		}
		main_interaction_done = true;
	}
	update(millis_left);
}


// -----------------------------------------------------------------------------------------------------------

DiddlDelphinbootDolphin::DiddlDelphinbootDolphin(double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume) {	
	seilreisst_anim.load_from_files(DIDDL_DELPHINBOOT_DELPHIN_SEIL_REISST,70,24);
	seilreisst = new Sprite(&seilreisst_anim, -seilreisst_anim.get_width(), 600.0-190.0, 160.0, 0.0);
	seilreisst->set_loop_callback(this);
	
	delphin_anim.load_from_files(DIDDL_DELPHINBOOT_DELPHIN_SCHWIMMT_WEG,70,25);
	delphin = new Sprite(&delphin_anim, -delphin_anim.get_width(), 600.0-190.0, 160.0, 0.0);
	
	delphin_call_buffer = AudioSource::loadBuffer(DIDDL_DELPHINBOOT_DELPHIN);
	delphin_call = new AudioSource(delphin_call_buffer, true);
	if (delphin_call != 0) {
		delphin_call->set_volume(scene_sound_volume);
	}
	
	active = false;
	without_rope = false;
}

DiddlDelphinbootDolphin::~DiddlDelphinbootDolphin() {
	if (delphin_call != 0) {
		delphin_call->stop();
		delete delphin_call;
		delphin_call = 0;
	}
	if (seilreisst != 0) {
		delete seilreisst;
		seilreisst = 0;
	}
	if (delphin != 0) {
		delete delphin;
		delphin = 0;
	}
}

void DiddlDelphinbootDolphin::update(double millis) {
	if (!active || seilreisst == 0 || delphin == 0) {
		return;
	}
	bool finished = false;
	if (!without_rope) {
		seilreisst->update(millis);
		if (seilreisst->get_x() >= 800.0) {
			finished = true;
		}
	}else {
		delphin->update(millis);
		if (delphin->get_x() >= 800.0) {
			finished = true;
		}
	}

	if (finished) {
		this->stop();
	}
}

void DiddlDelphinbootDolphin::draw() {
	if (!active || seilreisst == 0 || delphin == 0) {
		return;
	}
	if (!without_rope) {
		seilreisst->draw();
	}else {
		delphin->draw();
	}
}

void DiddlDelphinbootDolphin::click(double x, double y){
}

void DiddlDelphinbootDolphin::start() {
	if (seilreisst == 0 || delphin == 0) {
		return;
	}
	seilreisst->set_position(-seilreisst_anim.get_width(), seilreisst->get_y());
	
	seilreisst->set_anim_time(0.0);
	delphin->set_anim_time(0.0);
	
	if (delphin_call != 0) {
		delphin_call->play();
	}
	
	without_rope = false;
	active = true;
}

void DiddlDelphinbootDolphin::start(double x) {
	if (seilreisst == 0 || delphin == 0) {
		return;
	}
	this->start();
	seilreisst->set_position(x+235, seilreisst->get_y());
}

void DiddlDelphinbootDolphin::stop() {
	if (delphin_call != 0) {
		delphin_call->stop();
	}
	this->active = false;
}

void DiddlDelphinbootDolphin::mute() {
	if (delphin_call != 0) {
		delphin_call->set_volume(0.0);
	}
}

void DiddlDelphinbootDolphin::unmute() {
	if (delphin_call != 0) {
		delphin_call->set_volume(get_scene_sound_volume());
	}
}

// Given callback function will never be called by this class.
void DiddlDelphinbootDolphin::set_finished_callback(void (*callback)()) {
}

void DiddlDelphinbootDolphin::on_animation_loop_finished(double millis_left) {
	if (seilreisst == 0 || delphin == 0 || without_rope) {
		return;
	}
	delphin->set_position(seilreisst->get_x(), delphin->get_y());
	without_rope = true;
}

bool DiddlDelphinbootDolphin::is_active() {
	return active;
}


