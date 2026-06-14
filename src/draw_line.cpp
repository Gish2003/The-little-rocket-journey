#include "draw_line.h"
#include <cmath>
#include <cstdlib>

void ddaLine(Framebuffer& fb, int x0, int y0, int x1, int y1, Color c, float depth) {
    int dx = x1 - x0;
    int dy = y1 - y0;
    int steps = std::max(std::abs(dx), std::abs(dy));
    if (steps == 0) {
        fb.setPixel(x0, y0, c, depth);
        return;
    }
    float xInc = dx / static_cast<float>(steps);
    float yInc = dy / static_cast<float>(steps);
    float x = static_cast<float>(x0);
    float y = static_cast<float>(y0);
    for (int i = 0; i <= steps; ++i) {
        fb.setPixel(static_cast<int>(std::lround(x)),
                    static_cast<int>(std::lround(y)), c, depth);
        x += xInc;
        y += yInc;
    }
}

void bresenhamLine(Framebuffer& fb, int x0, int y0, int x1, int y1, Color c, float depth) {
    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;

    while (true) {
        fb.setPixel(x0, y0, c, depth);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x0 += sx; }
        if (e2 <  dx) { err += dx; y0 += sy; }
    }
}
