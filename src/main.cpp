#include "config.h"
#include "framebuffer.h"
#include "timeline.h"
#include "ppm.h"

#include <GL/freeglut.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <chrono>

// Single global framebuffer (heap-allocated: ~5 MB is too big for the stack).
static std::unique_ptr<Framebuffer> g_fb;
static float g_time = 0.0f;
static std::chrono::steady_clock::time_point g_last;

static void display() {
    g_fb->clear(Color{0, 0, 0});
    renderTimeline(*g_fb, g_time);
    glClear(GL_COLOR_BUFFER_BIT);
    glRasterPos2i(-1, -1);                 // bottom-left origin
    g_fb->present();
    glutSwapBuffers();                     // <-- Double Buffering deliverable
}

static void timer(int) {
    auto now = std::chrono::steady_clock::now();
    float dt = std::chrono::duration<float>(now - g_last).count();
    g_last = now;

    g_time += dt;                          // time-based motion only
    if (g_time >= T_END) g_time = 0.0f;    // loop the whole journey

    glutPostRedisplay();
    glutTimerFunc(1000 / TARGET_FPS, timer, 0);
}

static int runHeadless(float T, const char* path) {
    g_fb = std::make_unique<Framebuffer>();
    g_fb->clear(Color{0, 0, 0});
    renderTimeline(*g_fb, T);
    if (!writePPM(*g_fb, path)) {
        std::fprintf(stderr, "Failed to write %s\n", path);
        return 1;
    }
    std::printf("Wrote frame T=%.2f to %s\n", T, path);
    return 0;
}

int main(int argc, char** argv) {
    // Headless self-check: ./rocket --frame T out.ppm  (no GLUT window).
    if (argc >= 4 && std::strcmp(argv[1], "--frame") == 0) {
        float T = (float)std::atof(argv[2]);
        return runHeadless(T, argv[3]);
    }

    g_fb = std::make_unique<Framebuffer>();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("The Little Rocket's Journey");

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    g_last = std::chrono::steady_clock::now();
    glutDisplayFunc(display);
    glutTimerFunc(1000 / TARGET_FPS, timer, 0);

    glutMainLoop();
    return 0;
}
