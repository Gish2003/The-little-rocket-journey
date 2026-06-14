#pragma once

// ---- Global rendering configuration (single source of truth) ----
constexpr int   WIDTH      = 960;
constexpr int   HEIGHT     = 720;
constexpr int   TARGET_FPS = 60;
constexpr float FAR_DEPTH  = 1e9f;   // default depth for flat 2D objects

// ---- Scene boundaries in global seconds ----
constexpr float T_TITLE   = 0.0f;
constexpr float T_DAWN    = 15.0f;
constexpr float T_LIFTOFF = 55.0f;
constexpr float T_ATMOS   = 95.0f;
constexpr float T_SPACE   = 125.0f;
constexpr float T_LANDING = 175.0f;
constexpr float T_OUTRO   = 210.0f;
constexpr float T_END     = 220.0f;
