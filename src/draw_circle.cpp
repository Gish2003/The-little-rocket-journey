#include "draw_circle.h"

static inline void plot8(Framebuffer& fb, int cx, int cy, int x, int y, Color c, float d) {
    fb.setPixel(cx + x, cy + y, c, d);
    fb.setPixel(cx - x, cy + y, c, d);
    fb.setPixel(cx + x, cy - y, c, d);
    fb.setPixel(cx - x, cy - y, c, d);
    fb.setPixel(cx + y, cy + x, c, d);
    fb.setPixel(cx - y, cy + x, c, d);
    fb.setPixel(cx + y, cy - x, c, d);
    fb.setPixel(cx - y, cy - x, c, d);
}

void midpointCircle(Framebuffer& fb, int cx, int cy, int r, Color c, float depth) {
    if (r < 0) return;
    int x = 0, y = r;
    int p = 1 - r;                       // initial decision parameter
    plot8(fb, cx, cy, x, y, c, depth);
    while (x < y) {
        ++x;
        if (p < 0) {
            p += 2 * x + 1;
        } else {
            --y;
            p += 2 * (x - y) + 1;
        }
        plot8(fb, cx, cy, x, y, c, depth);
    }
}

void bresenhamCircle(Framebuffer& fb, int cx, int cy, int r, Color c, float depth) {
    if (r < 0) return;
    int x = 0, y = r;
    int d = 3 - 2 * r;                   // Bresenham error term
    plot8(fb, cx, cy, x, y, c, depth);
    while (x <= y) {
        ++x;
        if (d > 0) {
            --y;
            d += 4 * (x - y) + 10;
        } else {
            d += 4 * x + 6;
        }
        plot8(fb, cx, cy, x, y, c, depth);
    }
}
