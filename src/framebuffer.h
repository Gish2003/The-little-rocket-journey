#pragma once
#include "config.h"
#include "types.h"

// Our own software framebuffer: an RGB colour array + a parallel depth array.
// EVERY drawing routine in the project plots through setPixel(). No scene file
// touches OpenGL; only present() blits via a single glDrawPixels.
struct Framebuffer {
    Color color[HEIGHT][WIDTH];
    float depth[HEIGHT][WIDTH];

    void  clear(Color bg);                          // color=bg, depth=FAR_DEPTH
    void  setPixel(int x, int y, Color c);          // bounds-checked plot (no z-test)
    void  setPixel(int x, int y, Color c, float z); // Z-BUFFER: write only if z < depth
    Color getPixel(int x, int y) const;             // for boundary/flood fill
    void  present() const;                          // glDrawPixels of our RGB buffer
};
