#pragma once
#include "framebuffer.h"
#include "types.h"

// Scan-line polygon fill (edge-table / active-edge crossings).
void scanLineFill(Framebuffer&, const Polygon& poly, Color fill, float depth = FAR_DEPTH);

// Boundary fill (4-connected), explicit stack: fill until `boundary` colour is hit.
void boundaryFill(Framebuffer&, int x, int y, Color boundary, Color fill);

// Flood fill (4-connected), explicit stack: replace `target` colour with `fill`.
void floodFill(Framebuffer&, int x, int y, Color target, Color fill);
