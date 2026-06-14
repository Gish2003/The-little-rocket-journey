#pragma once
#include "framebuffer.h"

// Digital Differential Analyzer line rasteriser.
void ddaLine(Framebuffer&, int x0, int y0, int x1, int y1, Color c, float depth = FAR_DEPTH);

// Bresenham integer-only line rasteriser (all octants).
void bresenhamLine(Framebuffer&, int x0, int y0, int x1, int y1, Color c, float depth = FAR_DEPTH);
