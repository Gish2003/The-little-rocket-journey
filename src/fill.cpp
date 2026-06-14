#include "fill.h"
#include <vector>
#include <algorithm>
#include <cmath>

void scanLineFill(Framebuffer& fb, const Polygon& poly, Color fill, float depth) {
    const auto& v = poly.verts;
    int n = static_cast<int>(v.size());
    if (n < 3) return;

    // Vertical extent of the polygon.
    float yminf = v[0].y, ymaxf = v[0].y;
    for (const auto& p : v) {
        yminf = std::min(yminf, p.y);
        ymaxf = std::max(ymaxf, p.y);
    }
    int ymin = static_cast<int>(std::ceil(yminf));
    int ymax = static_cast<int>(std::floor(ymaxf));

    for (int y = ymin; y <= ymax; ++y) {
        float yc = y + 0.5f;             // sample at pixel centre
        std::vector<float> xs;
        for (int i = 0; i < n; ++i) {
            const Point& a = v[i];
            const Point& b = v[(i + 1) % n];
            // Edge straddles the scanline?
            if ((a.y <= yc && b.y > yc) || (b.y <= yc && a.y > yc)) {
                float t = (yc - a.y) / (b.y - a.y);
                xs.push_back(a.x + t * (b.x - a.x));
            }
        }
        std::sort(xs.begin(), xs.end());
        for (size_t i = 0; i + 1 < xs.size(); i += 2) {
            int xL = static_cast<int>(std::ceil(xs[i] - 0.5f));
            int xR = static_cast<int>(std::floor(xs[i + 1] - 0.5f));
            for (int x = xL; x <= xR; ++x)
                fb.setPixel(x, y, fill, depth);
        }
    }
}

void boundaryFill(Framebuffer& fb, int x, int y, Color boundary, Color fill) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    std::vector<Point> stack;            // explicit stack (no recursion)
    stack.push_back({(float)x, (float)y});
    while (!stack.empty()) {
        Point p = stack.back();
        stack.pop_back();
        int px = (int)p.x, py = (int)p.y;
        if (px < 0 || px >= WIDTH || py < 0 || py >= HEIGHT) continue;
        Color cur = fb.getPixel(px, py);
        if (cur == boundary || cur == fill) continue;
        fb.setPixel(px, py, fill);
        stack.push_back({(float)(px + 1), (float)py});
        stack.push_back({(float)(px - 1), (float)py});
        stack.push_back({(float)px, (float)(py + 1)});
        stack.push_back({(float)px, (float)(py - 1)});
    }
}

void floodFill(Framebuffer& fb, int x, int y, Color target, Color fill) {
    if (target == fill) return;
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    std::vector<Point> stack;            // explicit stack (no recursion)
    stack.push_back({(float)x, (float)y});
    while (!stack.empty()) {
        Point p = stack.back();
        stack.pop_back();
        int px = (int)p.x, py = (int)p.y;
        if (px < 0 || px >= WIDTH || py < 0 || py >= HEIGHT) continue;
        if (fb.getPixel(px, py) != target) continue;
        fb.setPixel(px, py, fill);
        stack.push_back({(float)(px + 1), (float)py});
        stack.push_back({(float)(px - 1), (float)py});
        stack.push_back({(float)px, (float)(py + 1)});
        stack.push_back({(float)px, (float)(py - 1)});
    }
}
