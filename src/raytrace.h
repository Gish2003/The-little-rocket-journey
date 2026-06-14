#pragma once
#include "framebuffer.h"
#include "types.h"
#include <vector>

// Simplified 2D ray lighting + shadow. For a coarse grid of pixels, cast a ray
// toward `light`; if the ray hits an occluder polygon the pixel is darkened,
// otherwise it is brightened toward the light by `intensity` * falloff.
// Used only in Scene 2 (exhaust glow) and Scene 5 (lander shadow).
void rayLightAndShadow(Framebuffer&, Point light,
                       const std::vector<SceneObject>& occluders, float intensity);
