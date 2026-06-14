#include "scenes.h"
#include "scene_util.h"
#include "rocket.h"
#include "../fill.h"
#include "../draw_line.h"
#include "../draw_circle.h"
#include <cmath>

// Scene 1 — Dawn at launchpad.
// Exercises: all line + circle, all 3 fills, Morphing (sky), Kinematics (sun).
namespace scene1 {

static const float LEN = 40.0f;          // scene length (T_LIFTOFF - T_DAWN)

void draw(Framebuffer& fb, float t) {
    float p = clamp01(t / LEN);          // 0..1 over the scene

    // --- Morphing sky: night/dawn -> day, vertical gradient between two palettes.
    Color topNight{20, 24, 60},   botNight{120, 70, 90};
    Color topDay  {90, 150, 230}, botDay  {210, 225, 245};
    float m = easeInOut(p);
    Color topC = lerpC(topNight, topDay, m);
    Color botC = lerpC(botNight, botDay, m);
    for (int y = 0; y < HEIGHT; ++y) {
        float f = y / (float)(HEIGHT - 1);
        Color row = lerpC(botC, topC, f);
        for (int x = 0; x < WIDTH; ++x) fb.color[y][x] = row;
    }

    // A few fading stars at the start.
    if (p < 0.5f) drawStars(fb, 90, t, 3u);

    // --- Kinematics: the sun rises along an eased arc.
    Body sun;
    float rise = easeInOut(p);
    int sunX = (int)(WIDTH * 0.78f);
    int sunY = (int)(HEIGHT * 0.18f + rise * HEIGHT * 0.55f);
    int sunR = 46;
    fillDisc(fb, sunX, sunY, sunR, lerpC(Color{255, 170, 90}, Color{255, 240, 170}, m));
    midpointCircle(fb, sunX, sunY, sunR, Color{255, 220, 150});       // Midpoint circle
    midpointCircle(fb, sunX, sunY, sunR + 6, Color{255, 200, 120});

    // --- Ground (Scan-Line Fill on a large polygon).
    int gY = (int)(HEIGHT * 0.22f);
    Polygon ground;
    ground.verts = { {0,0}, {(float)WIDTH,0}, {(float)WIDTH,(float)gY}, {0,(float)gY} };
    scanLineFill(fb, ground, lerpC(Color{40, 50, 40}, Color{70, 95, 60}, m));

    // --- Launchpad (DDA lines for the structure + Scan-Line fill for the slab).
    int padX = WIDTH / 2, padW = 95;
    Polygon slab;
    slab.verts = { {(float)(padX - padW), (float)gY},
                   {(float)(padX + padW), (float)gY},
                   {(float)(padX + padW), (float)(gY + 18)},
                   {(float)(padX - padW), (float)(gY + 18)} };
    scanLineFill(fb, slab, Color{70, 70, 78});

    // Gantry tower with DDA lines + trajectory guide.
    Color steel{110, 115, 125};
    ddaLine(fb, padX + padW - 10, gY + 18, padX + padW - 10, gY + 240, steel);
    ddaLine(fb, padX + padW - 10, gY + 240, padX + 20, gY + 240, steel);
    for (int i = 0; i < 6; ++i) {
        int yy = gY + 18 + i * 40;
        ddaLine(fb, padX + padW - 10, yy, padX + padW - 50, yy + 20, steel);
    }
    // Dashed trajectory guide rising from the pad (DDA).
    for (int i = 0; i < 10; ++i) {
        int y0 = gY + 30 + i * 45;
        ddaLine(fb, padX, y0, padX, y0 + 22, Color{200, 200, 120});
    }

    // --- Rocket on the pad (uses Bresenham/circle/fills inside drawRocket).
    drawRocket(fb, padX, gY + 18 + 95, 95.0f, 0.0f, 0.0f);

    // --- Boundary Fill demo: a small control-panel sign on the slab. Drawn
    // last, in a clear area, so its black outline fully encloses the seed.
    int bx = padX - 150, by = gY + 26;
    Color bcol{15, 15, 15};
    bresenhamLine(fb, bx, by, bx + 40, by, bcol);
    bresenhamLine(fb, bx + 40, by, bx + 40, by + 26, bcol);
    bresenhamLine(fb, bx + 40, by + 26, bx, by + 26, bcol);
    bresenhamLine(fb, bx, by + 26, bx, by, bcol);
    boundaryFill(fb, bx + 20, by + 13, bcol, Color{220, 60, 60});

    // --- Flood Fill demo: a "puddle" laid down in a unique base colour, then
    // flood-filled to a sky-reflecting tint (replaces the connected region).
    int px = padX + 140, py = gY - 12, prr = 24;
    Color puddleBase{30, 30, 30};
    fillDisc(fb, px, py, prr, puddleBase);
    floodFill(fb, px, py, puddleBase, lerpC(Color{40, 60, 90}, Color{120, 160, 210}, m));
    midpointCircle(fb, px, py, prr, Color{20, 30, 40});
}
} // namespace scene1
