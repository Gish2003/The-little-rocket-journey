#pragma once
#include "types.h"
#include <vector>

// Painter's algorithm: sort objects far -> near by depth; caller draws in order.
void painterSort(std::vector<SceneObject>& objs);

// Back-face test for a ring quad given an outward edge a->b and the view direction.
// Returns true if the face points away from the viewer (should be culled).
bool isBackFace(Point a, Point b, Vec2 viewDir);
