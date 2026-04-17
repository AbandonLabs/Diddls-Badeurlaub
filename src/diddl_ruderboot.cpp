#include <stdio.h>

#include "diddl_ruderboot.h"
#include "media.h"


DiddlRuderboot::DiddlRuderboot(ALuint rudern_buffer, double scene_sound_volume, double click_sound_volume)
		: Scene(scene_sound_volume, click_sound_volume), sinking_boat() {
	callback = 0;
	
	ruder_anim.load_from_files(DIDDL_RUDERBOOT_ANIMATION,70,19);
	ruder = new Sprite(&ruder_anim, -ruder_anim.get_width(), 600.0-110.0, 80, 0);	
	ruder->set_loop_callback(this);

	absaufen_anim.load_from_files(DIDDL_RUDERBOOT_RETTUNGSRING_AUFBLASEN,70,30);
	absaufen = new Sprite(&absaufen_anim, -absaufen_anim.get_width(), 600.0-110.0, 0, 0);
	absaufen->set_loop_callback(this);

	rettungsring_anim.load_from_files(DIDDL_RUDERBOOT_RETTUNGSRING_SCHWIMMEN,70,20);
	rettungsring = new Sprite(&rettungsring_anim, -rettungsring_anim.get_width(), 600.0-150.0, 80, 0);	
	
	rowing = new AudioSource(rudern_buffer, true);
	if (rowing != 0) {
		rowing->set_volume(scene_sound_volume);
	}
	auweia_buffer = AudioSource::loadBuffer(DIDDL_RUDERBOOT_AUWEIA);
	auweia = new AudioSource(auweia_buffer);
	if (auweia != 0) {
		auweia->set_volume(click_sound_volume);
	}
	weinen_buffer = AudioSource::loadBuffer(DIDDL_RUDERBOOT_WEINEN);
	weinen = new AudioSource(weinen_buffer, true);
	if (weinen != 0) {
		weinen->set_volume(scene_sound_volume);
	}
	
	active = false;
	should_start_sinking = false;
	is_sinking = false;
	main_interaction_done = false;
}

bool DiddlRuderboot::is_active() {
	return active;
}

DiddlRuderboot::~DiddlRuderboot() {
	if (rowing != 0) {
		rowing->stop();
		delete rowing;
		rowing = 0;
	}
	if (auweia != 0) {
		auweia->stop();
		delete auweia;
		auweia = 0;
	}
	if (weinen != 0) {
		weinen->stop();
		delete weinen;
		weinen = 0;
	}
	if (ruder != 0) {
		delete ruder;
		ruder = 0;
	}
	if (absaufen != 0) {
		delete absaufen;
		absaufen = 0;
	}
	if (rettungsring != 0) {
		delete rettungsring;
		rettungsring = 0;
	}
}

void DiddlRuderboot::update(double millis) {
	sinking_boat.update(millis);
	if (ruder == 0 || absaufen == 0 || rettungsring == 0 || !active)
		return;
	bool finished = false;
	if (!is_sinking) {
		ruder->update(millis);
		if (ruder->get_x() >= 800.0) {
			finished = true;
		}
	}else if (!main_interaction_done) {
		absaufen->update(millis);
	}else{
		if (rettungsring->get_x() <= 800.0) {
			rettungsring->update(millis);
			if (rettungsring->get_x() >= 800.0) {
				if (weinen != 0) {
					weinen->stop(); // abweichung vom original; im original heult diddl, bis diddl UND das boot weg sind
				}
			}
		}
		if (rettungsring->get_x() >= 800.0 && !sinking_boat.is_active()) {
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

void DiddlRuderboot::stop() {
	this->active = false;
	if (rowing != 0) {
		rowing->stop();
	}
	if (auweia != 0) {
		auweia->stop();
	}
	if (weinen != 0) {
		weinen->stop();
	}
	sinking_boat.stop();
}

void DiddlRuderboot::draw() {
	if (ruder == 0 || absaufen == 0 || rettungsring == 0 || !active)
		return;
	if (!is_sinking) {
		ruder->draw();
	}else if (!main_interaction_done) {
		absaufen->draw();
		sinking_boat.draw();
	}else{
		rettungsring->draw();
		sinking_boat.draw();
	}
}

void DiddlRuderboot::start() {
	if (ruder == 0 || absaufen == 0 || rettungsring == 0)
		return;
	ruder->set_position(-ruder_anim.get_width(), ruder->get_y());
	if (rowing != 0) {
		rowing->play();
	}
	ruder->set_anim_time(0.0);
	absaufen->set_anim_time(0.0);
	rettungsring->set_anim_time(0.0);
	active = true;
	should_start_sinking = false;
	is_sinking = false;
	main_interaction_done = false;
}

void DiddlRuderboot::mute() {
	if (rowing != 0) {
		rowing->set_volume(0.0);
	}
	if (weinen != 0) {
		weinen->set_volume(0.0);
	}
	if (auweia != 0) {
		auweia->set_volume(0.0);
	}
	sinking_boat.mute();
}

void DiddlRuderboot::unmute() {
	if (rowing != 0) {
		rowing->set_volume(get_scene_sound_volume());
	}
	if (weinen != 0) {
		weinen->set_volume(get_scene_sound_volume());
	}
	if (auweia != 0) {
		auweia->set_volume(get_click_sound_volume());
	}
	sinking_boat.unmute();
}

void DiddlRuderboot::set_finished_callback(void (*callback)()) {
	this->callback = callback;
}

void DiddlRuderboot::click(double x, double y) {
	if (!active || ruder == 0) {
		return;
	}
	if (x >= ruder->get_x() && x < ruder->get_x() + ruder_anim.get_width()
			&& y >= ruder->get_y()-ruder_anim.get_height() && y < ruder->get_y()
			&& !should_start_sinking) {
		should_start_sinking = true;
	}
}

void DiddlRuderboot::on_animation_loop_finished(double millis_left) {
	if (!active || ruder == 0 || absaufen == 0 || rettungsring == 0) {
		return;
	}
	if (should_start_sinking && !is_sinking) {
		sinking_boat.start(ruder->get_x());
		absaufen->set_position(ruder->get_x()+16,absaufen->get_y());
		if (rowing != 0) {
			rowing->stop();
		}
		if (auweia != 0) {
			auweia->play();
		}
		is_sinking = true;
	}else if (is_sinking && !main_interaction_done) {
		rettungsring->set_position(absaufen->get_x()+24, rettungsring->get_y());
		if (weinen != 0) {
			weinen->play();
		}
		main_interaction_done = true;
	}
	update(millis_left);
}


// -----------------------------------------------------------------------------------------------------------

DiddlRuderbootSinkingBoat::DiddlRuderbootSinkingBoat() {	
	sinken_anim.load_from_files(DIDDL_RUDERBOOT_BOOT_SINKEN,70,40);
	sinken = new Sprite(&sinken_anim, -sinken_anim.get_width(), 600.0-110.0, 0.0, -93.0);
	//sinken->set_loop_callback(this);
	//endet: y=370; zeit bis dahin: max. 40*0,07s; min. 39*0,07s;; min 93px/sek; max 95,3 px/sek
	
	fisch_anim.load_from_files(DIDDL_RUDERBOOT_FISCH,70,24);
	fisch = new Sprite(&fisch_anim, -fisch_anim.get_width(), 600.0-360.0, 80.0, 0.0);

	fisch_nimmt_anim.load_from_files(DIDDL_RUDERBOOT_BOOT_FISCH_KOMMT,70,21);
	fisch_nimmt = new Sprite(&fisch_nimmt_anim, -fisch_nimmt_anim.get_width(), 600.0-387.0, 0.0, 0.0);
	// y: 16px tiefer als letzte boot-sink-position; x: 58 px weiter links als letzte boot-sink-position
	// animation startet, wenn fisch an position (87; -26) in fisch_nimmt_anim, d.h. (29; -10) in sinken-animation ist.
	fisch_nimmt->set_loop_callback(this);

	abschleppen_anim.load_from_files(DIDDL_RUDERBOOT_BOOT_FISCH_SCHLEPPT_AB,70,10);
	abschleppen = new Sprite(&abschleppen_anim, -abschleppen_anim.get_width(), 600.0-387.0, -80.0, 0.0);
	
	active = false;
	at_seabed = false;
	fish_active = false;
	being_towed = false;
}

DiddlRuderbootSinkingBoat::~DiddlRuderbootSinkingBoat() {
	if (sinken != 0) {
		delete sinken;
		sinken = 0;
	}
	if (fisch != 0) {
		delete fisch;
		fisch = 0;
	}
	if (fisch_nimmt != 0) {
		delete fisch_nimmt;
		fisch_nimmt = 0;
	}
	if (abschleppen != 0) {
		delete abschleppen;
		abschleppen = 0;
	}
}

void DiddlRuderbootSinkingBoat::update(double millis) {
	if (!active || sinken == 0 || fisch == 0 || fisch_nimmt == 0 || abschleppen == 0) {
		return;
	}
	if (!at_seabed) {
		sinken->update(millis);
		if (sinken->get_y() <= 600.0-370.0) {
			//double over_time = (600.0-370.0-sinken->get_y())*1000.0/93.0;
			sinken->set_position(sinken->get_x(), 600.0-370.0);
			// force displaying last frame!!
			sinken->set_anim_time(39.5*70.0);
			fisch->set_position(-fisch_anim.get_width(),fisch->get_y());
			at_seabed = true;
		}
	}else if (!fish_active) {
		fisch->update(millis);
		if (fisch->get_x() >= sinken->get_x()+29.0) {
			fisch_nimmt->set_position(sinken->get_x()-57, fisch_nimmt->get_y());
			fish_active = true;
		}
	}else if (!being_towed) {
		fisch_nimmt->update(millis);
	}else {
		abschleppen->update(millis);
		if (abschleppen->get_x() < -abschleppen_anim.get_width()) {
			this->active = false;
		}
	}
}

void DiddlRuderbootSinkingBoat::draw() {
	if (!active || sinken == 0 || fisch == 0 || fisch_nimmt == 0 || abschleppen == 0) {
		return;
	}
	if (!at_seabed) {
		sinken->draw();
	}else if (!fish_active) {
		sinken->draw();
		fisch->draw();
	}else if (!being_towed) {
		fisch_nimmt->draw();
	}else {
		abschleppen->draw();
	}
}

void DiddlRuderbootSinkingBoat::click(double x, double y){
}

void DiddlRuderbootSinkingBoat::start() {
	if (sinken == 0 || fisch == 0 || fisch_nimmt == 0 || abschleppen == 0) {
		return;
	}
	sinken->set_position(-sinken_anim.get_width(), 600.0-110.0);
	sinken->set_speed(0.0, -93.0);
	
	sinken->set_anim_time(0.0);
	fisch->set_anim_time(0.0);
	fisch_nimmt->set_anim_time(0.0);
	abschleppen->set_anim_time(0.0);
	
	at_seabed = false;
	fish_active = false;
	being_towed = false;
	active = true;
}

void DiddlRuderbootSinkingBoat::start(double x) {
	if (sinken == 0 || fisch == 0 || fisch_nimmt == 0 || abschleppen == 0) {
		return;
	}
	this->start();
	sinken->set_position(x, sinken->get_y());
}

void DiddlRuderbootSinkingBoat::stop() {
	this->active = false;
}

void DiddlRuderbootSinkingBoat::mute() {
}

void DiddlRuderbootSinkingBoat::unmute() {
}

// Given callback function will never be called by this class.
void DiddlRuderbootSinkingBoat::set_finished_callback(void (*callback)()) {
}

void DiddlRuderbootSinkingBoat::on_animation_loop_finished(double millis_left) {
	// only called: fisch_nimmt => abschleppen.
	if (!active || sinken == 0 || fisch == 0 || fisch_nimmt == 0 || abschleppen == 0) {
		return;
	}
	abschleppen->set_position(fisch_nimmt->get_x(), abschleppen->get_y());
	being_towed = true;
}

bool DiddlRuderbootSinkingBoat::is_active() {
	return active;
}


