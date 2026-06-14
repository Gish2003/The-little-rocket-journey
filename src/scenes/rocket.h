#pragma once
#include "../framebuffer.h"
#include "../draw_line.h"
#include "../draw_circle.h"
#include "../fill.h"
#include "scene_util.h"
#include <cmath>

// Draw the rocket centred at (cx,cy) with body half-height h, tilted by angle
// (radians, 0 = upright). Uses Bresenham lines for the body outline, the circle
// algorithm for the nose tip & porthole, boundary/scanline fill for the body.
// flameLen > 0 draws an exhaust flame below the rocket.
inline void drawRocket(Framebuffer& fb, float cx, float cy, float h,
                       float angle, float flameLen, float depth = FAR_DEPTH) {
    float ca = std::cos(angle), sa = std::sin(angle);
    auto rot = [&](float lx, float ly) -> Point {
        return { cx + lx * ca - ly * sa, cy + lx * sa + ly * ca };
    };

    float w = h * 0.34f;                 // body half-width
    // Body as a polygon (rounded later by nose circle): rectangle + tapered nose.
    Point bl = rot(-w, -h);
    Point br = rot( w, -h);
    Point tr = rot( w,  h * 0.5f);
    Point tl = rot(-w,  h * 0.5f);
    Point noseTip = rot(0,  h * 1.25f);

    Polygon body;
    body.verts = { bl, br, tr, noseTip, tl };
    scanLineFill(fb, body, Color{225, 228, 235}, depth);

    // Body outline (Bresenham).
    auto L = [&](Point a, Point b, Color c) {
        bresenhamLine(fb, (int)a.x, (int)a.y, (int)b.x, (int)b.y, c, depth);
    };
    Color edge{90, 96, 110};
    L(bl, br, edge); L(br, tr, edge); L(tr, noseTip, edge);
    L(noseTip, tl, edge); L(tl, bl, edge);

    // Nose cone tip accent (circle algorithm).
    Point nb = rot(0, h * 0.5f);
    bresenhamCircle(fb, (int)nb.x, (int)nb.y, (int)(w * 0.9f), Color{200, 60, 60}, depth);

    // Porthole (midpoint circle outline + filled disc).
    Point port = rot(0, h * 0.05f);
    int pr = (int)(w * 0.55f);
    fillDisc(fb, (int)port.x, (int)port.y, pr, Color{120, 200, 250}, depth);
    midpointCircle(fb, (int)port.x, (int)port.y, pr, Color{40, 70, 110}, depth);

    // Fins (filled triangles via scanline).
    Polygon finL; finL.verts = { rot(-w, -h), rot(-w * 2.0f, -h), rot(-w, -h * 0.3f) };
    Polygon finR; finR.verts = { rot( w, -h), rot( w * 2.0f, -h), rot( w, -h * 0.3f) };
    scanLineFill(fb, finL, Color{200, 60, 60}, depth);
    scanLineFill(fb, finR, Color{200, 60, 60}, depth);

    // Exhaust flame.
    if (flameLen > 1.0f) {
        float flick = 0.85f + 0.15f * std::sin(cy * 0.5f);
        float fl = flameLen * flick;
        Point fTip = rot(0, -h - fl);
        Polygon flameOuter; flameOuter.verts = { rot(-w * 0.8f, -h), rot(w * 0.8f, -h), fTip };
        scanLineFill(fb, flameOuter, Color{255, 140, 30}, depth);
        Polygon flameInner; flameInner.verts =
            { rot(-w * 0.4f, -h), rot(w * 0.4f, -h), rot(0, -h - fl * 0.6f) };
        scanLineFill(fb, flameInner, Color{255, 235, 120}, depth);
    }
}
