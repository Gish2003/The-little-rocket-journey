#pragma once
#include "framebuffer.h"

// Midpoint circle algorithm (decision-variable form).
void midpointCircle(Framebuffer&, int cx, int cy, int r, Color c, float depth = FAR_DEPTH);

// Bresenham circle algorithm (integer error-term form).
void bresenhamCircle(Framebuffer&, int cx, int cy, int r, Color c, float depth = FAR_DEPTH);
