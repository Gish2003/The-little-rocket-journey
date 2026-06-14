#include "scenes.h"
#include "scene_util.h"
#include "rocket.h"
#include "../raytrace.h"
#include "../draw_circle.h"
#include "../fill.h"
#include "../draw_line.h"
#include <cmath>
#include <vector>

// Scene 5 — Moon landing.
// Exercises: Kinematics (decel, flag arm), Ray Tracing (lander shadow),
//            Morphing (flight pose -> landed/upright pose).
namespace scene5 {

static const float LEN = 35.0f;          // T_OUTRO - T_LANDING

void draw(Framebuffer& fb, float t) {
    float p = clamp01(t / LEN);
    fb.clear(Color{4, 5, 14});
    drawStars(fb, 200, t, 9u);

    // A big blue Earth hanging in the black sky.
    fillDisc(fb, (int)(WIDTH * 0.82f), (int)(HEIGHT * 0.80f), 60, Color{60, 110, 200});
    fillDisc(fb, (int)(WIDTH * 0.82f) - 18, (int)(HEIGHT * 0.80f) + 10, 22, Color{80, 160, 110});
    midpointCircle(fb, (int)(WIDTH * 0.82f), (int)(HEIGHT * 0.80f), 60, Color{120, 170, 240});

    // --- Moon surface (curved horizon via filled disc + craters).
    int moonCx = WIDTH / 2, moonCy = -HEIGHT * 2 + 60, moonR = (int)(HEIGHT * 2.4f);
    fillDisc(fb, moonCx, moonCy, moonR, Color{180, 180, 190});
    int surfaceY = moonCy + moonR;            // top of the moon at screen
    for (int i = 0; i < 9; ++i) {
        int cxp = (int)(hashRand(i * 7u) * WIDTH);
        int cyp = surfaceY - 20 - (int)(hashRand(i * 7u + 1u) * 80);
        int cr = 10 + (int)(hashRand(i) * 22);
        midpointCircle(fb, cxp, cyp, cr, Color{140, 140, 150});
        fillDisc(fb, cxp, cyp, cr - 2, Color{160, 160, 170});
    }

    // --- Kinematics: rocket decelerates onto the surface (eased descent).
    float touch = easeInOut(clamp01(p / 0.55f));     // 0..1 during descent
    float startY = HEIGHT * 0.95f;
    float landY  = surfaceY + 70.0f;
    float ry = lerpf(startY, landY, touch);
    bool landed = p >= 0.55f;

    // --- Morphing: flight pose (tilted, flame) -> landed pose (upright, no flame).
    float morph = clamp01((p - 0.45f) / 0.2f);       // pose blend window
    float angle = lerpf(0.25f, 0.0f, morph);
    float flame = lerpf(70.0f, 0.0f, morph);

    float rx = WIDTH * 0.5f;

    // --- Ray Tracing (2D): lander casts a shadow on the surface from Earth-light.
    if (touch > 0.3f) {
        Point light{ (float)(WIDTH * 0.82f), (float)(HEIGHT * 0.80f) };  // Earth as light
        std::vector<SceneObject> occ;
        SceneObject body;
        float h = 75.0f, w = 26.0f;
        body.poly.verts = { {rx - w, ry - h}, {rx + w, ry - h}, {rx + w, ry + h}, {rx - w, ry + h} };
        occ.push_back(body);
        rayLightAndShadow(fb, light, occ, 0.4f);
    }

    drawRocket(fb, rx, ry, 75.0f, angle, flame);

    // --- Flag planting (kinematics: the flag arm swings up after landing).
    if (landed) {
        float arm = easeInOut(clamp01((p - 0.6f) / 0.25f));
        int poleX = (int)(rx + 70);
        int poleBase = (int)(surfaceY + 40);
        int poleTop = poleBase + (int)(110 * arm);
        bresenhamLine(fb, poleX, poleBase, poleX, poleTop, Color{230, 230, 230});   // pole
        // Flag cloth waves a little (vertices animated).
        if (arm > 0.2f) {
            int fw = (int)(60 * arm);
            Polygon flag;
            float wv = std::sin(t * 4.0f) * 6.0f;
            flag.verts = {
                { (float)poleX, (float)poleTop },
                { (float)(poleX + fw), (float)(poleTop - 8 + wv) },
                { (float)(poleX + fw), (float)(poleTop - 34 + wv) },
                { (float)poleX, (float)(poleTop - 30) }
            };
            scanLineFill(fb, flag, Color{210, 40, 40});
        }
    }
}
} // namespace scene5
