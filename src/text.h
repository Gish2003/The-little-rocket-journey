#pragma once
#include "framebuffer.h"
#include <string>

// Minimal 5x7 bitmap font rendered through setPixel (no GL text).
// scale multiplies each font pixel into a scale x scale block.
void drawText(Framebuffer&, const std::string& s, int x, int y, int scale, Color c);

// Width in pixels that drawText would occupy for string s at the given scale.
int  textWidth(const std::string& s, int scale);
