#include "scenes.h"
#include "scene_util.h"
#include "rocket.h"
#include "../raytrace.h"
#include "../fill.h"
#include "../draw_line.h"
#include <cmath>
#include <vector>

// Scene 2 — Liftoff.
// Exercises: Kinematics/Dynamics (ascent), Ray Tracing (exhaust glow on pad).
namespace scene2 {

static const float LEN = 40.0f;          // T_ATMOS - T_LIFTOFF

// Integrate the ascent deterministically from t=0 each call so a single
// --frame render reproduces the exact height.
static float rocketHeight(float t) {
    Body b;
    b.pos = {0, 0};
    const float dt = 1.0f / 120.0f;
    for (float s = 0; s < t; s += dt) {
        float a = thrustVsGravity(s);
        integrate(b, Vec2{0, a}, dt);
        if (b.pos.y < 0) { b.pos.y = 0; b.vel.y = 0; }
    }
    return b.pos.y;
}

void draw(Framebuffer& fb, float t) {
    float p = clamp01(t / LEN);

    // Sky darkens slightly as the rocket climbs (approaching atmosphere).
    Color top = lerpC(Color{90, 150, 230}, Color{30, 50, 110}, p);
    Color bot = lerpC(Color{210, 225, 245}, Color{120, 150, 200}, p);
    for (int y = 0; y < HEIGHT; ++y) {
        Color row = lerpC(bot, top, y / (float)(HEIGHT - 1));
        for (int x = 0; x < WIDTH; ++x) fb.color[y][x] = row;
    }

    int gY = (int)(HEIGHT * 0.22f);
    int padX = WIDTH / 2;

    // Ground + pad scroll downward as the rocket rises (camera follows rocket).
    float climb = rocketHeight(t) * 0.25f;     // scaled to pixels
    int groundTop = gY - (int)climb;
    if (groundTop > -40) {
        Polygon ground;
        ground.verts = { {0, (float)(groundTop - 400)}, {(float)WIDTH, (float)(groundTop - 400)},
                         {(float)WIDTH, (float)groundTop}, {0, (float)groundTop} };
        scanLineFill(fb, ground, Color{70, 95, 60});
        Polygon slab;
        slab.verts = { {(float)(padX - 95), (float)groundTop},
                       {(float)(padX + 95), (float)groundTop},
                       {(float)(padX + 95), (float)(groundTop + 18)},
                       {(float)(padX - 95), (float)(groundTop + 18)} };
        scanLineFill(fb, slab, Color{70, 70, 78});
    }

    // Rocket climbs; stays roughly centred vertically once airborne.
    float ry = gY + 95 + std::min(climb, (float)(HEIGHT * 0.45f));
    if (climb > HEIGHT * 0.45f) ry = gY + 95 + HEIGHT * 0.45f;
    float sway = std::sin(t * 1.5f) * 4.0f * p;
    float flame = 70.0f + 40.0f * std::sin(t * 12.0f) * 0.2f + 60.0f * p;

    drawRocket(fb, padX + sway, ry, 95.0f, sway * 0.0015f, flame);

    // --- Ray Tracing (2D): exhaust glow lighting the pad early in the launch.
    if (p < 0.45f && climb < HEIGHT * 0.3f) {
        Point light{ (float)padX, ry - 130.0f };     // flame source
        std::vector<SceneObject> occ;                 // pad slab occludes sideways
        SceneObject pad;
        pad.poly.verts = { {(float)(padX - 95), (float)(groundTop)},
                           {(float)(padX + 95), (float)(groundTop)},
                           {(float)(padX + 95), (float)(groundTop + 18)},
                           {(float)(padX - 95), (float)(groundTop + 18)} };
        occ.push_back(pad);
        rayLightAndShadow(fb, light, occ, 0.6f * (1.0f - p / 0.45f));
    }

    // Smoke puffs at the base (filled discs fading out).
    for (int i = 0; i < 6; ++i) {
        float age = std::fmod(t * 0.8f + i * 0.4f, 2.4f);
        int sxp = padX + (int)((i - 3) * 22 + std::sin(t + i) * 10);
        int syp = groundTop + (int)(age * 30);
        if (syp < HEIGHT) {
            unsigned char g = (unsigned char)std::max(0.0f, 150 - age * 55);
            fillDisc(fb, sxp, syp, (int)(8 + age * 10), Color{g, g, g});
        }
    }
}
} // namespace scene2
