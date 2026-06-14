#include "morph.h"
#include <algorithm>

float lerpf(float a, float b, float t) {
    return a + (b - a) * t;
}

Color lerpColor(Color a, Color b, float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    auto mix = [&](unsigned char x, unsigned char y) {
        return (unsigned char)(x + (y - x) * t + 0.5f);
    };
    return Color{ mix(a.r, b.r), mix(a.g, b.g), mix(a.b, b.b) };
}

Polygon morphPoly(const Polygon& a, const Polygon& b, float t) {
    Polygon out;
    size_t n = std::min(a.verts.size(), b.verts.size());
    out.verts.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        out.verts.push_back({
            lerpf(a.verts[i].x, b.verts[i].x, t),
            lerpf(a.verts[i].y, b.verts[i].y, t)
        });
    }
    return out;
}
