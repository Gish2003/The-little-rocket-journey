# The Little Rocket's Journey

A ~3.5 minute 2D animation in C++ with MinGW + freeglut. A rocket waits on a
launchpad at dawn, lifts off, flies through the atmosphere and deep space past
the planets, then lands on the moon and plants a flag.

Everything visible is drawn into our **own software framebuffer** via `setPixel`
and our own rasterisation algorithms. OpenGL/GLUT is used only for the window,
the main loop, the timer, double buffering, and a single `glDrawPixels` per frame.

## Build

```bash
make            # dynamic build (needs freeglut.dll on PATH / beside rocket.exe)
make static     # static build, no DLL needed
make clean
```

The MinGW-w64 toolchain here provides the freeglut headers/libs, so no extra
`-Iinclude -Llib` is needed. (Add them if you vendor freeglut locally.)

## Run

```bash
./rocket.exe                         # play the animation in a window (loops)
./rocket.exe --frame 20.0 out.ppm    # headless: render ONE frame to a PPM
```

## Algorithm → where it shows

| Algorithm            | File              | On screen                                   |
|----------------------|-------------------|---------------------------------------------|
| DDA line             | draw_line         | Launchpad structure, trajectory guides (S1) |
| Bresenham line       | draw_line         | Rocket body, flag pole, cloud outlines      |
| Midpoint circle      | draw_circle       | Sun, planets, portholes                     |
| Bresenham circle     | draw_circle       | Moon, rocket nose, craters                  |
| Cohen-Sutherland     | clipping          | Cloud segments clipped to window (S3)       |
| Liang-Barsky         | clipping          | Motion-streak lines clipped (S3)            |
| Sutherland-Hodgman   | clipping          | Nebula clipped to circular porthole (S4)    |
| Scan-line fill       | fill              | Ground, launchpad, rocket body, planets     |
| Boundary fill        | fill              | Control-panel sign on the pad (S1)          |
| Flood fill           | fill              | Puddle (S1), title & outro backgrounds      |
| Z-buffer             | framebuffer       | Moon crossing in front of a planet (S4)     |
| Painter's            | visibility        | Depth-layered planets far→near (S4)         |
| Back-face culling    | visibility        | Rear ring quads of the spinning planet (S4) |
| Ray tracing (2D)     | raytrace          | Exhaust glow (S2), lander shadow (S5)       |
| Double buffering     | main (GLUT_DOUBLE)| Flicker-free throughout                     |
| Morphing             | morph             | Sunrise sky; flight→landed rocket pose      |
| Kinematics/Dynamics  | kinematics        | Sun rise, ascent, descent, flag plant       |

## Scene timeline

| #  | Scene               | Global       | Length |
|----|---------------------|--------------|--------|
| 0  | Title card          | 0:00–0:15    | 15s    |
| 1  | Dawn at launchpad   | 0:15–0:55    | 40s    |
| 2  | Liftoff             | 0:55–1:35    | 40s    |
| 3  | Through atmosphere  | 1:35–2:05    | 30s    |
| 4  | Deep space          | 2:05–2:55    | 50s    |
| 5  | Moon landing        | 2:55–3:30    | 35s    |
| 6  | Outro / credits     | 3:30–3:40    | 10s    |

Boundaries live in `src/config.h` (the single source of truth).
