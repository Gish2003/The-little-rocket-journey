# CLAUDE.md — The Little Rocket's Journey

A ~3.5 minute **2D animation** built in **C++ with MinGW + freeglut (GLUT)** for a Computer Graphics course. A rocket waits on a launchpad at dawn, lifts off, flies through space past the planets, and lands on the moon to plant a flag.

This file is the contract for building the project. Read it fully before writing code. Follow the file map and function signatures exactly so the pieces compile together.

---

## THE ONE HARD RULE

This is a CG course: the grade is on the algorithms, not on OpenGL. So:

- **Render into our own software framebuffer** (a 2D colour array + a parallel depth array). Every shape is plotted with our own `setPixel`.
- **OpenGL/GLUT is allowed ONLY for:** opening the window, the main loop, the timer, double buffering, and one `glDrawPixels` per frame that blits our framebuffer.
- **BANNED for scene content:** `GL_LINES`, `GL_POLYGON`, `GL_TRIANGLES`, `glutSolidSphere`, `gluDisk`, `glRect*`, any GL line/fill. If a GL call draws scene content, do not use it — implement the algorithm instead.

When in doubt: *"Does this GL call draw something the rubric wants me to implement?"* If yes, it's banned.

---

## BUILD / RUN / VERIFY

Toolchain: MinGW-w64 `g++`. freeglut headers in `include/GL/`, libs in `lib/`, `freeglut.dll` beside the exe for the dynamic build.

```bash
# Build (dynamic; needs freeglut.dll next to rocket.exe)
g++ -std=c++17 -O2 src/*.cpp src/scenes/*.cpp -Iinclude -Llib \
    -o rocket.exe -lfreeglut -lopengl32 -lglu32

# Build (static; no DLL needed)
g++ -std=c++17 -O2 -DFREEGLUT_STATIC src/*.cpp src/scenes/*.cpp -Iinclude -Llib \
    -o rocket.exe -lfreeglut_static -lopengl32 -lglu32 -lwinmm -lgdi32

# Run the animation
./rocket.exe

# HEADLESS SELF-CHECK (no window): render ONE frame at time T seconds to a PPM image.
# Use this to verify rendering after each implementation step.
./rocket.exe --frame 20.0 out.ppm
```

Linker note (MinGW): source files first, libraries last; keep `-lopengl32 -lglu32` after `-lfreeglut`. `undefined reference to WinMain` => freeglut not linked or wrong order.

A `Makefile` should expose `make` (dynamic), `make static`, `make clean`. Keep its flags identical to the commands above.

### How to verify without a human
There are no unit tests; verification is visual. The `--frame T out.ppm` mode renders a single frame through the same code path **without creating a GLUT window** (it calls the timeline + framebuffer directly and writes a PPM). After each step, render a frame from the relevant scene and inspect/save the PPM. Implement this mode early (Step 2 below).

---

## ARCHITECTURE

A **timeline of scenes** draws into **one software framebuffer**, blitted to a GLUT double-buffered window each frame.

```
GLUT timer (~60 Hz) ── update(dt): advance global clock + physics
                    └─ glutPostRedisplay()
GLUT display ── fb.clear(bg)
            └─ timeline.render(fb, t)   // selects active scene, calls scene.draw(fb, localTime)
            └─ fb.present()             // glDrawPixels of our RGB buffer
            └─ glutSwapBuffers()        // == the Double Buffering deliverable
```

Headless mode skips GLUT entirely: `clear -> timeline.render(fb, T) -> writePPM(fb, path)`.

### Coordinate convention (decide once, obey everywhere)
Origin **bottom-left**, +y up. `glDrawPixels` reads bottom-to-top, so a bottom-left framebuffer blits upright with no flip. Document any deviation here.

### Config (`config.h`)
```cpp
constexpr int   WIDTH = 960, HEIGHT = 720;
constexpr int   TARGET_FPS = 60;
constexpr float FAR_DEPTH = 1e9f;     // default depth for flat 2D objects
// Scene boundaries in global seconds (single source of truth):
constexpr float T_TITLE=0, T_DAWN=15, T_LIFTOFF=55, T_ATMOS=95,
                T_SPACE=125, T_LANDING=175, T_OUTRO=210, T_END=220;
```

---

## FILE MAP + REQUIRED SIGNATURES

Implement these signatures verbatim so files link. `Color{unsigned char r,g,b;}`, `Point{float x,y;}`, `Polygon{std::vector<Point> verts;}` live in `types.h`.

```
src/
  config.h        // constants above
  types.h         // Color, Point, Vec2, Polygon, SceneObject{Polygon poly; float depth; Color color;}
  framebuffer.cpp/.h
  draw_line.cpp/.h
  draw_circle.cpp/.h
  clipping.cpp/.h
  fill.cpp/.h
  visibility.cpp/.h
  raytrace.cpp/.h
  morph.cpp/.h
  kinematics.cpp/.h
  timeline.cpp/.h
  ppm.cpp/.h       // writePPM(const Framebuffer&, const char* path)
  main.cpp         // GLUT init OR headless --frame dispatch
  scenes/
    scene1_dawn.cpp ... scene6_outro.cpp   // each: void draw(Framebuffer&, float localTime);
```

### framebuffer.h — the heart of the project
```cpp
struct Framebuffer {
  Color color[HEIGHT][WIDTH];
  float depth[HEIGHT][WIDTH];
  void clear(Color bg);                         // color=bg, depth=FAR_DEPTH
  void setPixel(int x,int y, Color c);          // bounds-checked plot (no z-test)
  void setPixel(int x,int y, Color c, float z); // Z-BUFFER: write only if z < depth[y][x]
  Color getPixel(int x,int y) const;            // for boundary/flood fill
  void present() const;                         // glDrawPixels(WIDTH,HEIGHT,GL_RGB,GL_UNSIGNED_BYTE,color)
};
```
**Every drawing routine plots through `setPixel`.** No scene file calls OpenGL.

### draw_line.h
```cpp
void ddaLine(Framebuffer&, int x0,int y0,int x1,int y1, Color c, float depth=FAR_DEPTH);
void bresenhamLine(Framebuffer&, int x0,int y0,int x1,int y1, Color c, float depth=FAR_DEPTH);
```

### draw_circle.h
```cpp
void midpointCircle(Framebuffer&, int cx,int cy,int r, Color c, float depth=FAR_DEPTH);
void bresenhamCircle(Framebuffer&, int cx,int cy,int r, Color c, float depth=FAR_DEPTH);
```

### clipping.h  (clip to a rectangular window, plus polygon clip)
```cpp
struct Rect { int xmin,ymin,xmax,ymax; };
// Return false if fully rejected; else clip endpoints in place, then caller draws the segment.
bool cohenSutherland(Rect win, float& x0,float& y0,float& x1,float& y1);
bool liangBarsky   (Rect win, float& x0,float& y0,float& x1,float& y1);
Polygon sutherlandHodgman(const Polygon& subject, const Polygon& clipWindow);
```

### fill.h  (use an EXPLICIT STACK — no deep recursion)
```cpp
void scanLineFill(Framebuffer&, const Polygon& poly, Color fill, float depth=FAR_DEPTH);
void boundaryFill(Framebuffer&, int x,int y, Color boundary, Color fill); // stack-based
void floodFill   (Framebuffer&, int x,int y, Color target,   Color fill); // stack-based
```

### visibility.h
```cpp
void painterSort(std::vector<SceneObject>& objs);          // sort far->near by depth, caller draws in order
bool isBackFace(Point a, Point b, Vec2 viewDir);           // signed-area / normal test for ring quads
// (Z-Buffer itself is framebuffer.setPixel(x,y,c,z).)
```

### raytrace.h  (simplified 2D)
```cpp
// Cast rays from `light` over the scene; darken pixels whose ray to the light hits an occluder.
void rayLightAndShadow(Framebuffer&, Point light,
                       const std::vector<SceneObject>& occluders, float intensity);
```
Keep it coarse (sample a grid or only along light direction). Use only in Scene 2 (exhaust glow) and Scene 5 (lander shadow).

### morph.h
```cpp
Color lerpColor(Color a, Color b, float t);
Polygon morphPoly(const Polygon& a, const Polygon& b, float t); // a,b MUST have equal vertex counts
```

### kinematics.h
```cpp
struct Body { Vec2 pos, vel; float angle, angVel; };
void integrate(Body&, Vec2 accel, float dt);   // semi-implicit Euler
// Helpers: thrustVsGravity profile, easing for sun-rise and deceleration.
```

### timeline.h
```cpp
void renderTimeline(Framebuffer& fb, float globalTime); // pick scene from config bounds, call scene.draw(fb, localTime)
```

### main.cpp
- If argv has `--frame T path`: build a Framebuffer, `clear`, `renderTimeline(fb, T)`, `writePPM(fb, path)`, exit. **No GLUT.**
- Else: `glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB)`, window WIDTH×HEIGHT, timer at ~60 FPS advancing a global clock, display callback does clear→renderTimeline→present→`glutSwapBuffers`. Loop/hold on `globalTime >= T_END`.

---

## ALGORITHM → LOCATION → SCENE

| Algorithm | File | Where it shows on screen |
|---|---|---|
| DDA Line | draw_line | Launchpad + trajectory guides |
| Bresenham Line | draw_line | Rocket body, flag pole, cloud outlines |
| Midpoint Circle | draw_circle | Sun, planets, portholes |
| Bresenham Circle | draw_circle | Moon, rocket nose |
| Cohen-Sutherland | clipping | Clip cloud segments at screen edges (Scene 3) |
| Liang-Barsky | clipping | Clip motion-streak lines (Scene 3) |
| Sutherland-Hodgman | clipping | Clip nebula polygon to circular porthole (Scene 4) |
| Scan-Line Fill | fill | Ground, launchpad, large polygons |
| Boundary Fill | fill | Rocket body interior |
| Flood Fill | fill | Sky / space background |
| Z-Buffer | framebuffer | Moon crossing a planet, per-pixel (Scene 4) |
| Painter's | visibility | Whole space scene depth-layered far→near |
| Back-Face | visibility | Cull rear ring quads of spinning ringed planet |
| Ray Tracing (2D) | raytrace | Exhaust glow on pad (S2); lander shadow (S5) |
| Double Buffering | main (GLUT_DOUBLE) | Flicker-free throughout |
| Morphing | morph | Sky sunrise→day; rocket flight→landed pose |
| Kinematics/Dynamics | kinematics | Sun rise, ascent, drift, decel, flag arm |

**2.5D framing for the visibility group:** this is 2D, so each `SceneObject` carries `depth`. Painter's sorts by `depth`; Z-Buffer resolves a real per-pixel overlap (moon over planet); Back-Face treats the ring as small quads and culls those facing away as it rotates. State this in the report so it reads as intentional.

---

## SCENE TIMELINE (~3:40)

Each scene file gets a **local time** starting at 0. Boundaries come from `config.h`.

| # | Scene | Global | Len | Exercises |
|---|---|---|---|---|
| 0 | Title card | 0:00–0:15 | 15s | Bresenham line, Flood Fill |
| 1 | Dawn at launchpad | 0:15–0:55 | 40s | all line+circle, all 3 fills, Morphing (sky), Kinematics (sun) |
| 2 | Liftoff | 0:55–1:35 | 40s | Kinematics/Dynamics, Ray Tracing (glow), Double Buffering |
| 3 | Through atmosphere | 1:35–2:05 | 30s | Cohen-Sutherland + Liang-Barsky clipping |
| 4 | Deep space | 2:05–2:55 | 50s | Painter's, Z-Buffer, Back-Face, Sutherland-Hodgman |
| 5 | Moon landing | 2:55–3:30 | 35s | Kinematics (decel, flag), Ray Tracing (shadow), Morphing (pose) |
| 6 | Outro / credits | 3:30–3:40 | 10s | flag wave (kinematics), Flood Fill, team names |

Scenes should be as deterministic from `localTime` as possible; reset any physics `Body` state on scene entry.

---

## IMPLEMENTATION ORDER (compile after EVERY step)

1. `types.h`, `config.h`, `framebuffer.cpp` (clear/setPixel/getPixel/present), `ppm.cpp`. **Build.**
2. `main.cpp` with `--frame` headless dispatch + minimal timeline stub that fills the screen. `./rocket.exe --frame 0 out.ppm` should produce a solid PPM. Then add the GLUT window path. **Build + check PPM.**
3. `draw_line` + `draw_circle`. Add a test scene drawing lines/circles; verify via `--frame`. **Build + check PPM.**
4. `fill` (stack-based). Verify a filled polygon + flooded background. **Build + check PPM.**
5. Scenes 1 then 2: morphing sky + kinematics ascent + ray-traced glow. **Build + check frames at T=30 and T=70.**
6. `clipping` + Scene 3. **Build + check frame at T=110.**
7. `visibility` + `raytrace` finalize + Scene 4 (depth/Z/back-face/porthole). **Build + check frame at T=140.**
8. Scene 5 landing (decel, shadow, pose morph) + Scene 6 outro + Scene 0 title. **Build + full run.**
9. Tune durations to land in 3–4 min; verify both build targets.

---

## GOTCHAS

- **Recursive flood/boundary fill overflows the stack** on big regions. Use `std::stack<Point>` (or scan-line flood). Never recurse a full-screen fill.
- **Colour matching in fills:** boundary/flood compare colours for equality — fill flat regions, or compare with a small tolerance. No gradients inside fill targets.
- **Upside-down image:** chosen origin is bottom-left to match `glDrawPixels`; if you change it, flip the blit.
- **Depth source:** every `SceneObject` must set `depth`, or Painter's/Z-Buffer order is undefined; default unset to `FAR_DEPTH`.
- **Ray tracing cost:** keep it coarse and only in Scenes 2 and 5.
- **Runtime DLL:** dynamic build needs `freeglut.dll` beside `rocket.exe`; otherwise use the static target.
- **Time-based motion only:** drive everything from `dt`/`localTime`, never a frame counter.

---

## DONE WHEN

- Clean checkout builds with the documented command on MinGW.
- Plays start to finish, 3–4 min, flicker-free.
- Every algorithm in the table is implemented from scratch (no banned GL calls) and visibly on screen.
- `--frame T out.ppm` works for headless verification.
