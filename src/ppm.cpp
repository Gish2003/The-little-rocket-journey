#include "ppm.h"
#include <cstdio>

bool writePPM(const Framebuffer& fb, const char* path) {
    std::FILE* f = std::fopen(path, "wb");
    if (!f) return false;

    std::fprintf(f, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    // Our framebuffer row 0 is the bottom; PPM expects top row first, so flip.
    for (int y = HEIGHT - 1; y >= 0; --y) {
        for (int x = 0; x < WIDTH; ++x) {
            const Color& c = fb.color[y][x];
            unsigned char rgb[3] = {c.r, c.g, c.b};
            std::fwrite(rgb, 1, 3, f);
        }
    }

    std::fclose(f);
    return true;
}
