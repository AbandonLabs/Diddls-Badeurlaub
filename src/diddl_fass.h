#ifndef DIDDL_FASS_H
#define DIDDL_FASS_H

#include "scene.h"
#include "animation.h"
#include "sprite.h"
#include "audio_source.h"

class DiddlFass : public Scene {

private:
	Animation   fass_anim;
	Sprite*     fass;

	Animation   fass_ups_anim;
	Sprite*     fass_ups;

	ALuint      upsala_buffer;
	AudioSource* upsala;

	void (*callback)();

	bool active;
	bool should_say_upsala;
	bool is_saying_upsala;
	double time_until_upsala_sound;

public:
	DiddlFass(double scene_sound_volume, double click_sound_volume);
	~DiddlFass() override;

	void update(double millis) override;
	void draw()                override;
	void click(double x, double y) override;
	void mute()                override;
	void unmute()              override;

	void start()               override;
	void stop()                override;
	void set_finished_callback(void (*cb)()) override;
	void on_animation_loop_finished(double millis_left) override;
	bool is_active()           override;
};

#endif

