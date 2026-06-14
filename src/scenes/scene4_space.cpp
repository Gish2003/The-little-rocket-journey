#include "scenes.h"
#include "scene_util.h"
#include "rocket.h"
#include "../visibility.h"
#include "../clipping.h"
#include "../draw_circle.h"
#include "../fill.h"
#include <cmath>
#include <vector>

// Scene 4 — Deep space.
// Exercises: Painter's, Z-Buffer (moon crossing a planet), Back-Face (ring),
//            Sutherland-Hodgman (nebula clipped to a circular porthole).
namespace scene4 {

static const float LEN = 50.0f;          // T_LANDING - T_SPACE

// Approximate a circle with a polygon (for Sutherland-Hodgman clip window).
static Polygon circlePoly(float cx, float cy, float r, int seg) {
    Polygon p;
    for (int i = 0; i < seg; ++i) {
        float a = (float)i / seg * 6.2831853f;
        p.verts.push_back({ cx + std::cos(a) * r, cy + std::sin(a) * r });
    }
    return p;
}

void draw(Framebuffer& fb, float t) {
    float p = clamp01(t / LEN);
    fb.clear(Color{3, 4, 12});
    drawStars(fb, 220, t, 5u);

    // --- Painter's algorithm: depth-layered planets drawn far -> near.
    std::vector<SceneObject> planets;
    auto addPlanet = [&](float cx, float cy, float r, Color c, float depth) {
        SceneObject o; o.depth = depth; o.color = c;
        o.poly = circlePoly(cx, cy, r, 4);          // marker poly (centre via verts)
        o.poly.verts.insert(o.poly.verts.begin(), { cx, cy });   // store centre + r-info
        o.poly.verts.push_back({ r, 0 });
        planets.push_back(o);
    };
    // Drift planets slowly across the field.
    addPlanet(WIDTH * 0.20f + 8 * std::sin(t * 0.2f), HEIGHT * 0.70f, 70,  Color{120, 90, 200}, 900.0f);
    addPlanet(WIDTH * 0.78f, HEIGHT * 0.30f, 95, Color{200, 130, 70},  600.0f);
    addPlanet(WIDTH * 0.55f, HEIGHT * 0.62f, 40, Color{80, 160, 130}, 1200.0f);

    painterSort(planets);                            // far -> near
    for (auto& o : planets) {
        float cx = o.poly.verts[0].x, cy = o.poly.verts[0].y;
        float r  = o.poly.verts.back().x;
        fillDisc(fb, (int)cx, (int)cy, (int)r, o.color);
        midpointCircle(fb, (int)cx, (int)cy, (int)r, lerpC(o.color, Color{255,255,255}, 0.3f));
    }

    // --- Back-Face culling: a ringed planet. The ring is a band of small quads;
    // quads whose outward normal faces away from the viewer are culled.
    float ringCx = WIDTH * 0.78f, ringCy = HEIGHT * 0.30f;
    float spin = t * 0.6f;
    Vec2 viewDir{ 0.0f, 1.0f };                       // viewer looks along +y here
    int quads = 48;
    for (int i = 0; i < quads; ++i) {
        float a0 = spin + (float)i / quads * 6.2831853f;
        float a1 = spin + (float)(i + 1) / quads * 6.2831853f;
        float rin = 110.0f, rout = 140.0f;
        // Ring drawn in perspective-ish ellipse (squash y).
        Point inA{ ringCx + std::cos(a0) * rin, ringCy + std::sin(a0) * rin * 0.32f };
        Point inB{ ringCx + std::cos(a1) * rin, ringCy + std::sin(a1) * rin * 0.32f };
        Point outA{ ringCx + std::cos(a0) * rout, ringCy + std::sin(a0) * rout * 0.32f };
        // Cull back faces of the ring.
        if (isBackFace(inA, inB, viewDir)) continue;
        Polygon q; q.verts = {
            inA, inB,
            { ringCx + std::cos(a1) * rout, ringCy + std::sin(a1) * rout * 0.32f },
            outA
        };
        scanLineFill(fb, q, Color{210, 200, 160});
    }

    // --- Z-Buffer: the moon crosses in front of / behind a planet, resolved
    // per-pixel by depth. Moon sweeps horizontally; its depth dips in front
    // of the orange planet mid-sweep.
    float moonX = lerpf(WIDTH * 0.05f, WIDTH * 0.95f, clamp01((std::sin(t * 0.5f) + 1) * 0.5f));
    float moonY = HEIGHT * 0.30f;
    float moonR = 38;
    float moonDepth = 550.0f;                          // nearer than orange planet (600)
    // Re-draw orange planet via z-buffer so overlap is per-pixel resolved.
    // (Orange planet depth 600 already drawn; now plot moon with z to show z-test.)
    for (int dy = -(int)moonR; dy <= (int)moonR; ++dy) {
        int span = (int)std::sqrt(std::max(0.0f, moonR * moonR - dy * dy));
        for (int dx = -span; dx <= span; ++dx) {
            float shade = 1.0f - 0.25f * (dx + span) / (2 * span + 1);
            Color mc{ (unsigned char)(200 * shade), (unsigned char)(200 * shade), (unsigned char)(210 * shade) };
            fb.setPixel((int)moonX + dx, (int)moonY + dy, mc, moonDepth);
        }
    }
    bresenhamCircle(fb, (int)moonX, (int)moonY, (int)moonR, Color{160,160,170}, moonDepth);

    // --- Sutherland-Hodgman: a nebula polygon clipped to a circular porthole,
    // shown as a vignette inset (the rocket window onto a coloured nebula).
    float portCx = WIDTH * 0.22f, portCy = HEIGHT * 0.26f, portR = 90;
    Polygon nebula;
    for (int i = 0; i < 9; ++i) {
        float a = (float)i / 9 * 6.2831853f + t * 0.3f;
        float r = 70.0f + 50.0f * std::sin(a * 2.0f + t);
        nebula.verts.push_back({ portCx + std::cos(a) * r, portCy + std::sin(a) * r });
    }
    Polygon window = circlePoly(portCx, portCy, portR, 24);
    Polygon clipped = sutherlandHodgman(nebula, window);
    if (clipped.verts.size() >= 3)
        scanLineFill(fb, clipped, Color{120, 60, 160});
    midpointCircle(fb, (int)portCx, (int)portCy, (int)portR, Color{200, 200, 230});
    midpointCircle(fb, (int)portCx, (int)portCy, (int)portR + 3, Color{120, 120, 150});

    // The rocket cruises across, gently tumbling.
    float rx = lerpf(WIDTH * 0.30f, WIDTH * 0.62f, p);
    float ry = HEIGHT * 0.5f + 30 * std::sin(t * 0.4f);
    drawRocket(fb, rx, ry, 70.0f, 0.4f + std::sin(t * 0.3f) * 0.2f, 55.0f);
}
} // namespace scene4
