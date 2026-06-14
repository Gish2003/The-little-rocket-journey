#include "kinematics.h"
#include <algorithm>

void integrate(Body& b, Vec2 accel, float dt) {
    // Semi-implicit Euler: update velocity first, then position with new velocity.
    b.vel = b.vel + accel * dt;
    b.pos = b.pos + b.vel * dt;
    b.angVel += 0.0f;                    // angular accel applied by caller if needed
    b.angle += b.angVel * dt;
}

float thrustVsGravity(float localTime) {
    // Gravity constant downward; thrust ramps up then sustains.
    const float g = 120.0f;
    float thrust;
    if (localTime < 1.0f)      thrust = 0.0f;            // ignition hold
    else if (localTime < 4.0f) thrust = 130.0f + (localTime - 1.0f) * 90.0f;
    else                       thrust = 400.0f;          // sustained climb
    return thrust - g;
}

float easeInOut(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);   // smoothstep
}
