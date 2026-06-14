#include "visibility.h"
#include <algorithm>

void painterSort(std::vector<SceneObject>& objs) {
    // Larger depth = farther; draw farthest first.
    std::sort(objs.begin(), objs.end(),
              [](const SceneObject& a, const SceneObject& b) {
                  return a.depth > b.depth;
              });
}

bool isBackFace(Point a, Point b, Vec2 viewDir) {
    // Outward normal of edge a->b (rotate edge by -90): (dy, -dx).
    float ex = b.x - a.x, ey = b.y - a.y;
    Vec2 normal{ ey, -ex };
    float dot = normal.x * viewDir.x + normal.y * viewDir.y;
    // viewDir points from surface toward the viewer; if the normal faces away
    // from the viewer (dot <= 0) the face is a back-face.
    return dot <= 0.0f;
}
