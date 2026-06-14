#pragma once
#include "../framebuffer.h"

// Each scene draws into the framebuffer using a scene-local time (seconds from 0).
namespace scene0 { void draw(Framebuffer&, float localTime); }  // Title card
namespace scene1 { void draw(Framebuffer&, float localTime); }  // Dawn at launchpad
namespace scene2 { void draw(Framebuffer&, float localTime); }  // Liftoff
namespace scene3 { void draw(Framebuffer&, float localTime); }  // Through atmosphere
namespace scene4 { void draw(Framebuffer&, float localTime); }  // Deep space
namespace scene5 { void draw(Framebuffer&, float localTime); }  // Moon landing
namespace scene6 { void draw(Framebuffer&, float localTime); }  // Outro / credits
