#ifndef SEABED_MANAGER_H
#define SEABED_MANAGER_H

#include "animation.h"
#include "renderable.h"
#include "sprite.h"

static constexpr int SEABED_OBJECT_COUNT = 32;

/* Manages fixed seabed decorations (algae and rocks).
 * Objects are shown or hidden based on the frequency setting. */
class SeabedManager : public Renderable {

private:
    Sprite*  objects[SEABED_OBJECT_COUNT];
    double   frequency;
    int      anim_count;
    Animation** animations;
    void cleanup();

    /* Minimum frequency threshold for each object to be shown.
     * Indexed in the same order as objects[]. */
    static const double min_frequency[SEABED_OBJECT_COUNT];

public:
    explicit SeabedManager(double frequency);
    ~SeabedManager() override;

    void update(double millis) override;
    void draw()                override;
};

#endif
