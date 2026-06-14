#include "scenes.h"
#include "scene_util.h"
#include "rocket.h"
#include "../clipping.h"
#include "../draw_line.h"
#include <cmath>

// Scene 3 — Through the atmosphere.
// Exercises: Cohen-Sutherland (clip cloud segments), Liang-Barsky (motion streaks).
namespace scene3 {

static const float LEN = 30.0f;          // T_SPACE - T_ATMOS

void draw(Framebuffer& fb, float t) {
    float p = clamp01(t / LEN);

    // Sky transitions from high-atmosphere blue to the black of space.
    Color top = lerpC(Color{30, 50, 110}, Color{4, 6, 18}, p);
    Color bot = lerpC(Color{120, 150, 200}, Color{20, 24, 55}, p);
    for (int y = 0; y < HEIGHT; ++y) {
        Color row = lerpC(bot, top, y / (float)(HEIGHT - 1));
        for (int x = 0; x < WIDTH; ++x) fb.color[y][x] = row;
    }
    if (p > 0.4f) drawStars(fb, (int)(120 * (p - 0.4f) / 0.6f), t, 11u);

    // Visible clip window (inset). Cloud and streak segments are clipped to it.
    Rect win{ 60, 60, WIDTH - 60, HEIGHT - 60 };
    // Draw the window border so clipping is obviously to its edges.
    bresenhamLine(fb, win.xmin, win.ymin, win.xmax, win.ymin, Color{80, 90, 120});
    bresenhamLine(fb, win.xmax, win.ymin, win.xmax, win.ymax, Color{80, 90, 120});
    bresenhamLine(fb, win.xmax, win.ymax, win.xmin, win.ymax, Color{80, 90, 120});
    bresenhamLine(fb, win.xmin, win.ymax, win.xmin, win.ymin, Color{80, 90, 120});

    // --- Cohen-Sutherland: clouds drift left; their outline segments are clipped.
    Color cloud{235, 240, 250};
    for (int c = 0; c < 5; ++c) {
        float baseX = WIDTH + 200 - std::fmod(t * 90.0f + c * 260.0f, WIDTH + 400.0f);
        float baseY = 140.0f + c * 110.0f;
        // A cloud as a set of segments forming a lumpy outline.
        const int N = 8;
        Point pts[N];
        for (int i = 0; i < N; ++i) {
            float ang = (float)i / N * 6.2831853f;
            float r = 50.0f + 16.0f * std::sin(ang * 3.0f + c);
            pts[i] = { baseX + std::cos(ang) * r, baseY + std::sin(ang) * r * 0.6f };
        }
        for (int i = 0; i < N; ++i) {
            float x0 = pts[i].x, y0 = pts[i].y;
            float x1 = pts[(i + 1) % N].x, y1 = pts[(i + 1) % N].y;
            if (cohenSutherland(win, x0, y0, x1, y1))
                bresenhamLine(fb, (int)x0, (int)y0, (int)x1, (int)y1, cloud);
        }
    }

    // --- Liang-Barsky: speed streaks rushing past, clipped to the window.
    Color streak = lerpC(Color{200, 220, 255}, Color{150, 180, 255}, p);
    for (int s = 0; s < 40; ++s) {
        float sx = hashRand(s * 3u) * WIDTH;
        float phase = std::fmod(t * 600.0f + hashRand(s) * HEIGHT, HEIGHT + 200.0f);
        float y0 = HEIGHT + 100 - phase;
        float x0 = sx, x1 = sx + 6.0f;
        float yy0 = y0, yy1 = y0 - 80.0f;       // vertical streak
        if (liangBarsky(win, x0, yy0, x1, yy1))
            bresenhamLine(fb, (int)x0, (int)yy0, (int)x1, (int)yy1, streak);
    }

    // Rocket near centre, tilting slightly as it pierces the sky.
    float tilt = -0.06f * std::sin(t * 0.8f);
    drawRocket(fb, WIDTH / 2.0f, HEIGHT * 0.5f, 90.0f, tilt, 80.0f + 30.0f * std::sin(t * 10.0f) * 0.2f);
}
} // namespace scene3
