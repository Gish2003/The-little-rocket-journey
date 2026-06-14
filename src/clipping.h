#pragma once
#include "types.h"

struct Rect { int xmin, ymin, xmax, ymax; };

// Cohen-Sutherland line clip. Returns false if fully rejected; otherwise clips
// the endpoints in place and the caller draws the surviving segment.
bool cohenSutherland(Rect win, float& x0, float& y0, float& x1, float& y1);

// Liang-Barsky parametric line clip. Same contract as above.
bool liangBarsky(Rect win, float& x0, float& y0, float& x1, float& y1);

// Sutherland-Hodgman polygon clip: subject clipped against a convex clip window.
Polygon sutherlandHodgman(const Polygon& subject, const Polygon& clipWindow);
