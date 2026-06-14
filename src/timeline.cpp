#include "timeline.h"
#include "config.h"
#include "scenes/scenes.h"

void renderTimeline(Framebuffer& fb, float t) {
    if (t < T_DAWN)         scene0::draw(fb, t - T_TITLE);
    else if (t < T_LIFTOFF) scene1::draw(fb, t - T_DAWN);
    else if (t < T_ATMOS)   scene2::draw(fb, t - T_LIFTOFF);
    else if (t < T_SPACE)   scene3::draw(fb, t - T_ATMOS);
    else if (t < T_LANDING) scene4::draw(fb, t - T_SPACE);
    else if (t < T_OUTRO)   scene5::draw(fb, t - T_LANDING);
    else                    scene6::draw(fb, t - T_OUTRO);
}
