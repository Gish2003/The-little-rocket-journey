#include "framebuffer.h"

#ifdef __has_include
#  if __has_include(<GL/freeglut.h>)
#    include <GL/freeglut.h>
#    define HAVE_GL 1
#  endif
#endif

void Framebuffer::clear(Color bg) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            color[y][x] = bg;
            depth[y][x] = FAR_DEPTH;
        }
    }
}

void Framebuffer::setPixel(int x, int y, Color c) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    color[y][x] = c;
}

void Framebuffer::setPixel(int x, int y, Color c, float z) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    // Z-Buffer test: smaller z is nearer. Use <= so flat 2D objects sharing the
    // default FAR_DEPTH still draw in paint order (equal depth = latest wins),
    // while genuine depth differences (moon vs planet) resolve correctly.
    if (z <= depth[y][x]) {
        color[y][x] = c;
        depth[y][x] = z;
    }
}

Color Framebuffer::getPixel(int x, int y) const {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return Color{0, 0, 0};
    return color[y][x];
}

void Framebuffer::present() const {
#ifdef HAVE_GL
    // Origin is bottom-left; glDrawPixels reads bottom-to-top, so no flip needed.
    glDrawPixels(WIDTH, HEIGHT, GL_RGB, GL_UNSIGNED_BYTE, color);
#endif
}
