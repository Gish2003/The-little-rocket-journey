#pragma once
#include "framebuffer.h"

// Write the framebuffer as a binary PPM (P6). Origin is bottom-left in our
// buffer; PPM is top-to-bottom, so we flip rows on write.
bool writePPM(const Framebuffer& fb, const char* path);
