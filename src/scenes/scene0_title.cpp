#include "scenes.h"
#include "scene_util.h"
#include "../text.h"
#include "../fill.h"
#include "../draw_line.h"
#include <cmath>

// Scene 0 — Title card. Exercises: Bresenham line, Flood Fill.
namespace scene0 {
void draw(Framebuffer& fb, float t) {
    // Dark space background, then Flood Fill from centre to prove the algorithm.
    fb.clear(Color{6, 8, 20});
    floodFill(fb, WIDTH / 2, HEIGHT / 2, Color{6, 8, 20}, Color{10, 12, 32});

    drawStars(fb, 160, t, 7u);

    // A framing border drawn with Bresenham lines.
    Color frame{70, 90, 160};
    int m = 40;
    bresenhamLine(fb, m, m, WIDTH - m, m, frame);
    bresenhamLine(fb, WIDTH - m, m, WIDTH - m, HEIGHT - m, frame);
    bresenhamLine(fb, WIDTH - m, HEIGHT - m, m, HEIGHT - m, frame);
    bresenhamLine(fb, m, HEIGHT - m, m, m, frame);

    // Title text fades in.
    float a = easeInOutClamp(t / 2.0f);
    Color title = lerpC(Color{6, 8, 20}, Color{255, 230, 120}, a);
    Color sub   = lerpC(Color{6, 8, 20}, Color{150, 200, 255}, a);

    const std::string t1 = "THE LITTLE ROCKET";
    const std::string t2 = "A JOURNEY TO THE MOON";
    drawText(fb, t1, (WIDTH - textWidth(t1, 5)) / 2, HEIGHT / 2 + 80, 5, title);
    drawText(fb, t2, (WIDTH - textWidth(t2, 3)) / 2, HEIGHT / 2 - 10, 3, sub);

    const std::string t3 = "COMPUTER GRAPHICS - 2D ANIMATION";
    drawText(fb, t3, (WIDTH - textWidth(t3, 2)) / 2, HEIGHT / 2 - 80, 2, sub);
}
} // namespace scene0
