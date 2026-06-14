#include "raytrace.h"
#include <cmath>
#include <algorithm>

// Ray-segment intersection: does segment p->q cross segment a->b?
static bool segHit(Point p, Point q, Point a, Point b) {
    auto cross = [](float ax, float ay, float bx, float by) { return ax * by - ay * bx; };
    float d1 = cross(q.x - p.x, q.y - p.y, a.x - p.x, a.y - p.y);
    float d2 = cross(q.x - p.x, q.y - p.y, b.x - p.x, b.y - p.y);
    float d3 = cross(b.x - a.x, b.y - a.y, p.x - a.x, p.y - a.y);
    float d4 = cross(b.x - a.x, b.y - a.y, q.x - a.x, q.y - a.y);
    return ((d1 > 0) != (d2 > 0)) && ((d3 > 0) != (d4 > 0));
}

static bool occluded(Point from, Point light, const std::vector<SceneObject>& occ) {
    for (const auto& o : occ) {
        const auto& v = o.poly.verts;
        int n = static_cast<int>(v.size());
        for (int i = 0; i < n; ++i) {
            if (segHit(from, light, v[i], v[(i + 1) % n])) return true;
        }
    }
    return false;
}

void rayLightAndShadow(Framebuffer& fb, Point light,
                       const std::vector<SceneObject>& occluders, float intensity) {
    const int STEP = 4;                  // coarse grid keeps cost low
    const float maxDist = 360.0f;        // light falloff radius
    for (int y = 0; y < HEIGHT; y += STEP) {
        for (int x = 0; x < WIDTH; x += STEP) {
            Point pt{ (float)x + 0.5f, (float)y + 0.5f };
            float dx = light.x - pt.x, dy = light.y - pt.y;
            float dist = std::sqrt(dx * dx + dy * dy);
            if (dist > maxDist) continue;

            float falloff = 1.0f - dist / maxDist;
            falloff *= falloff;
            bool inShadow = occluded(pt, light, occluders);
            float amt = intensity * falloff * (inShadow ? -0.55f : 1.0f);

            for (int yy = 0; yy < STEP; ++yy) {
                for (int xx = 0; xx < STEP; ++xx) {
                    int sx = x + xx, sy = y + yy;
                    Color c = fb.getPixel(sx, sy);
                    auto adj = [&](unsigned char ch) {
                        float v = ch + amt * 255.0f;
                        return (unsigned char)std::clamp(v, 0.0f, 255.0f);
                    };
                    fb.setPixel(sx, sy, Color{ adj(c.r), adj(c.g), adj(c.b) });
                }
            }
        }
    }
}
