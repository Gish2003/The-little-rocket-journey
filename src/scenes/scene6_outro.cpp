#include "scenes.h"
#include "scene_util.h"
#include "../text.h"
#include "../fill.h"
#include "../draw_line.h"
#include <cmath>

// Scene 6 — Outro / credits.
// Exercises: flag wave (kinematics), Flood Fill (background), team names.
namespace scene6 {

static const float LEN = 10.0f;          // T_END - T_OUTRO

void draw(Framebuffer& fb, float t) {
    // Flood Fill the whole background to a deep space colour.
    fb.clear(Color{2, 3, 10});
    floodFill(fb, WIDTH / 2, HEIGHT / 2, Color{2, 3, 10}, Color{8, 10, 26});
    drawStars(fb, 180, t, 13u);

    // A waving flag on the left (kinematics: sinusoidal vertex displacement).
    int poleX = (int)(WIDTH * 0.30f);
    int poleBot = (int)(HEIGHT * 0.35f);
    int poleTop = (int)(HEIGHT * 0.62f);
    bresenhamLine(fb, poleX, poleBot, poleX, poleTop, Color{220, 220, 220});
    const int N = 10;
    for (int i = 0; i < N; ++i) {
        float fx0 = poleX + (float)i / N * 90.0f;
        float fx1 = poleX + (float)(i + 1) / N * 90.0f;
        float wave0 = std::sin(t * 4.0f + i * 0.6f) * 8.0f * i / N;
        float wave1 = std::sin(t * 4.0f + (i + 1) * 0.6f) * 8.0f * (i + 1) / N;
        Polygon strip;
        strip.verts = {
            { fx0, poleTop + wave0 }, { fx1, poleTop + wave1 },
            { fx1, poleTop - 40 + wave1 }, { fx0, poleTop - 40 + wave0 }
        };
        scanLineFill(fb, strip, Color{210, 40, 40});
    }

    // Credits.
    float a = easeInOutClamp(t / 1.5f);
    Color c = lerpC(Color{2, 3, 10}, Color{255, 235, 160}, a);
    Color c2 = lerpC(Color{2, 3, 10}, Color{160, 200, 255}, a);

    const std::string l1 = "THE END";
    drawText(fb, l1, (WIDTH - textWidth(l1, 6)) / 2, (int)(HEIGHT * 0.72f), 6, c);

    const std::string l2 = "THANKS FOR WATCHING";
    drawText(fb, l2, (WIDTH - textWidth(l2, 3)) / 2, (int)(HEIGHT * 0.30f), 3, c2);

    const std::string l3 = "MADE WITH C++ AND OUR OWN RASTERISER";
    drawText(fb, l3, (WIDTH - textWidth(l3, 2)) / 2, (int)(HEIGHT * 0.20f), 2, c2);
}
} // namespace scene6
