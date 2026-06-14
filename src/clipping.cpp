#include "clipping.h"
#include <algorithm>

// ---- Cohen-Sutherland ----
enum { INSIDE = 0, LEFT = 1, RIGHT = 2, BOTTOM = 4, TOP = 8 };

static int outcode(Rect w, float x, float y) {
    int code = INSIDE;
    if (x < w.xmin) code |= LEFT;
    else if (x > w.xmax) code |= RIGHT;
    if (y < w.ymin) code |= BOTTOM;
    else if (y > w.ymax) code |= TOP;
    return code;
}

bool cohenSutherland(Rect w, float& x0, float& y0, float& x1, float& y1) {
    int c0 = outcode(w, x0, y0);
    int c1 = outcode(w, x1, y1);

    while (true) {
        if (!(c0 | c1)) return true;          // trivially accept
        if (c0 & c1)    return false;         // trivially reject

        int co = c0 ? c0 : c1;
        float x = 0, y = 0;
        if (co & TOP) {
            x = x0 + (x1 - x0) * (w.ymax - y0) / (y1 - y0);
            y = (float)w.ymax;
        } else if (co & BOTTOM) {
            x = x0 + (x1 - x0) * (w.ymin - y0) / (y1 - y0);
            y = (float)w.ymin;
        } else if (co & RIGHT) {
            y = y0 + (y1 - y0) * (w.xmax - x0) / (x1 - x0);
            x = (float)w.xmax;
        } else { // LEFT
            y = y0 + (y1 - y0) * (w.xmin - x0) / (x1 - x0);
            x = (float)w.xmin;
        }

        if (co == c0) { x0 = x; y0 = y; c0 = outcode(w, x0, y0); }
        else          { x1 = x; y1 = y; c1 = outcode(w, x1, y1); }
    }
}

// ---- Liang-Barsky ----
static bool clipTest(float p, float q, float& u1, float& u2) {
    if (p < 0) {
        float r = q / p;
        if (r > u2) return false;
        if (r > u1) u1 = r;
    } else if (p > 0) {
        float r = q / p;
        if (r < u1) return false;
        if (r < u2) u2 = r;
    } else if (q < 0) {
        return false;                         // parallel and outside
    }
    return true;
}

bool liangBarsky(Rect w, float& x0, float& y0, float& x1, float& y1) {
    float dx = x1 - x0, dy = y1 - y0;
    float u1 = 0.0f, u2 = 1.0f;
    if (clipTest(-dx, x0 - w.xmin, u1, u2) &&
        clipTest( dx, w.xmax - x0, u1, u2) &&
        clipTest(-dy, y0 - w.ymin, u1, u2) &&
        clipTest( dy, w.ymax - y0, u1, u2)) {
        float nx0 = x0 + u1 * dx, ny0 = y0 + u1 * dy;
        float nx1 = x0 + u2 * dx, ny1 = y0 + u2 * dy;
        x0 = nx0; y0 = ny0; x1 = nx1; y1 = ny1;
        return true;
    }
    return false;
}

// ---- Sutherland-Hodgman ----
// Clip window assumed convex and given in counter-clockwise order.
static bool insideEdge(const Point& a, const Point& b, const Point& p) {
    // left of directed edge a->b
    return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x) >= 0.0f;
}

static Point intersectEdge(const Point& a, const Point& b, const Point& p, const Point& q) {
    float a1 = b.y - a.y, b1 = a.x - b.x, c1 = a1 * a.x + b1 * a.y;
    float a2 = q.y - p.y, b2 = p.x - q.x, c2 = a2 * p.x + b2 * p.y;
    float det = a1 * b2 - a2 * b1;
    if (det == 0.0f) return q;               // parallel; degenerate
    return { (b2 * c1 - b1 * c2) / det, (a1 * c2 - a2 * c1) / det };
}

Polygon sutherlandHodgman(const Polygon& subject, const Polygon& clipWindow) {
    Polygon output = subject;
    int m = static_cast<int>(clipWindow.verts.size());
    for (int e = 0; e < m; ++e) {
        Point a = clipWindow.verts[e];
        Point b = clipWindow.verts[(e + 1) % m];
        Polygon input = output;
        output.verts.clear();
        int n = static_cast<int>(input.verts.size());
        if (n == 0) break;
        for (int i = 0; i < n; ++i) {
            Point cur = input.verts[i];
            Point prev = input.verts[(i + n - 1) % n];
            bool curIn = insideEdge(a, b, cur);
            bool prevIn = insideEdge(a, b, prev);
            if (curIn) {
                if (!prevIn) output.verts.push_back(intersectEdge(a, b, prev, cur));
                output.verts.push_back(cur);
            } else if (prevIn) {
                output.verts.push_back(intersectEdge(a, b, prev, cur));
            }
        }
    }
    return output;
}
