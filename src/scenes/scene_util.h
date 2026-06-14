#pragma once
#include "../framebuffer.h"
#include "../draw_circle.h"
#include "../draw_line.h"
#include "../types.h"
#include "../morph.h"
#include "../kinematics.h"
#include <algorithm>

// Convenience wrappers so scene code reads cleanly.
inline Color lerpC(Color a, Color b, float t) { return lerpColor(a, b, t); }
inline float clamp01(float t) { return std::clamp(t, 0.0f, 1.0f); }
inline float easeInOutClamp(float t) { return easeInOut(clamp01(t)); }

// Filled disc drawn as horizontal spans (each span via setPixel), so it still
// counts as our own rasterisation. Outline uses the circle algorithm separately.
inline void fillDisc(Framebuffer& fb, int cx, int cy, int r, Color c, float depth = FAR_DEPTH) {
    for (int dy = -r; dy <= r; ++dy) {
        int span = (int)(0.5f + __builtin_sqrtf((float)(r * r - dy * dy)));
        for (int dx = -span; dx <= span; ++dx)
            fb.setPixel(cx + dx, cy + dy, c, depth);
    }
}

// Deterministic pseudo-random in [0,1) from an integer seed (no <random> state).
inline float hashRand(unsigned int n) {
    n = (n << 13) ^ n;
    unsigned int m = (n * (n * n * 15731u + 789221u) + 1376312589u) & 0x7fffffffu;
    return m / 2147483648.0f;
}

// A fixed starfield: same stars every frame, twinkle driven by time.
inline void drawStars(Framebuffer& fb, int count, float t, unsigned int seed = 1u) {
    for (int i = 0; i < count; ++i) {
        int x = (int)(hashRand(seed + i * 2u) * WIDTH);
        int y = (int)(hashRand(seed + i * 2u + 1u) * HEIGHT);
        float tw = 0.6f + 0.4f * __builtin_sinf(t * 2.0f + i);
        unsigned char v = (unsigned char)(180 * tw + 60);
        fb.setPixel(x, y, Color{v, v, v});
        if (hashRand(seed + i) > 0.85f) {     // a few brighter stars
            fb.setPixel(x + 1, y, Color{v, v, v});
            fb.setPixel(x - 1, y, Color{v, v, v});
            fb.setPixel(x, y + 1, Color{v, v, v});
            fb.setPixel(x, y - 1, Color{v, v, v});
        }
    }
}
