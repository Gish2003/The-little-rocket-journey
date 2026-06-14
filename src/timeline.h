#pragma once
#include "framebuffer.h"

// Selects the active scene from the config bounds and calls its draw() with a
// scene-local time starting at 0.
void renderTimeline(Framebuffer& fb, float globalTime);
