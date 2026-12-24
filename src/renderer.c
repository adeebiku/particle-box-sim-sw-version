#include "renderer.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>


void renderer_clear(uint16_t *framebuffer, uint16_t colour) {
    // Special fast cases for BLACK and WHITE colours, as they'll be the most common colours to clear with
    if (colour == BLACK) {
        memset(framebuffer, 0, SCREEN_H * SCREEN_W * sizeof(uint16_t));
    } else if(colour == WHITE) {
        memset(framebuffer, 0xFF, SCREEN_H * SCREEN_W * sizeof(uint16_t));
    } else {
        for (int i = 0; i < SCREEN_H * SCREEN_W; i++) {
            framebuffer[i] = colour;
        }
    }
}

void renderer_draw_pixel(uint16_t *framebuffer, int x, int y, uint16_t colour) {
    framebuffer[y*SCREEN_W + x] = colour;
}

void renderer_draw_particle(uint16_t *framebuffer, int cx, int cy, int radius, uint16_t colour) {
    int this_point; // coordinate integer
    int up_bound, down_bound, left_bound, right_bound; // plain integer
    up_bound = cy - radius;
    down_bound = cy + radius;
    left_bound = cx - radius;
    right_bound = cx + radius;
    if (up_bound < 0 || left_bound < 0 || right_bound > SCREEN_W || down_bound > SCREEN_H) {
        // one of the bounds is out of range, so don't draw particle
        // NTS-B: might choose to draw partially in the future, not sure right now
        return;
    }


}