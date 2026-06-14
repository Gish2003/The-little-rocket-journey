#pragma once
#include "types.h"

// Linear interpolation between two colours.
Color lerpColor(Color a, Color b, float t);

// Linear scalar interpolation helper.
float lerpf(float a, float b, float t);

// Vertex-wise polygon morph. a and b MUST have equal vertex counts.
Polygon morphPoly(const Polygon& a, const Polygon& b, float t);
