#pragma once
#include <vector>
#include <cstdint>
#include "config.h"

// ---- Core value types ----
struct Color {
    unsigned char r = 0, g = 0, b = 0;
};

inline bool operator==(const Color& a, const Color& b) {
    return a.r == b.r && a.g == b.g && a.b == b.b;
}
inline bool operator!=(const Color& a, const Color& b) {
    return !(a == b);
}

struct Point {
    float x = 0.0f, y = 0.0f;
};

struct Vec2 {
    float x = 0.0f, y = 0.0f;
};

inline Vec2 operator+(Vec2 a, Vec2 b) { return {a.x + b.x, a.y + b.y}; }
inline Vec2 operator-(Vec2 a, Vec2 b) { return {a.x - b.x, a.y - b.y}; }
inline Vec2 operator*(Vec2 a, float s) { return {a.x * s, a.y * s}; }

struct Polygon {
    std::vector<Point> verts;
};

// A drawable object carrying its own depth for the visibility algorithms.
struct SceneObject {
    Polygon poly;
    float   depth = FAR_DEPTH;
    Color   color;
};
