#pragma once
#include "types.h"

struct Body {
    Vec2  pos{0, 0};
    Vec2  vel{0, 0};
    float angle  = 0.0f;
    float angVel = 0.0f;
};

// Semi-implicit (symplectic) Euler integration.
void integrate(Body&, Vec2 accel, float dt);

// Thrust-vs-gravity vertical acceleration profile for the ascent (units/s^2).
float thrustVsGravity(float localTime);

// Smoothstep easing in [0,1] for sun-rise and decelerations.
float easeInOut(float t);
