#include "renderer.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>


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
    // first confirm x and y describe a real pixel, and return without painting if they don't
    if (y >= SCREEN_H || y < 0 || x < 0 || x >= SCREEN_W) return;
    framebuffer[y*SCREEN_W + x] = colour;
}

void renderer_draw_particle(uint16_t *framebuffer, int cx, int cy, int radius, uint16_t colour) {
    int this_x, this_y, this_dist_sq; // moving pointer integers
    int up_bound, down_bound, left_bound, right_bound; // fixed bounds integers; 
    bool in_circle = 0;

    up_bound = cy - radius;
    down_bound = cy + radius;
    left_bound = cx - radius;
    right_bound = cx + radius;

    if (up_bound >= SCREEN_H || down_bound < 0 || left_bound >= SCREEN_W || right_bound < 0) {
        // particle is entirely outside of the screen, so skip fully.
        return;
    }

    // Particle not fully out of screen, so clamp any overspilt bounds
    // Clamping because no need to iterate nonexistent pixels
    up_bound    =   (up_bound >= 0)             ? up_bound      : 0;
    down_bound  =   (down_bound < SCREEN_H)     ? down_bound    : SCREEN_H-1;
    left_bound  =   (left_bound >= 0)           ? left_bound    : 0;
    right_bound =   (right_bound < SCREEN_W)    ? right_bound   : SCREEN_W-1;

    
    // Deprecated: 
    //      Formerly prevented partially overspilt particles from being rendered.
    //      Now this bound check is skipped so it simply just renders however much can be rendered.
    /*
    if (up_bound < 0 || left_bound < 0 || right_bound >= SCREEN_W || down_bound >= SCREEN_H) {
        // one of the bounds is out of range, so don't draw particle
        // NTS-B: might choose to draw partially in the future, not sure right now
        return;
    }
    */

    /*
        We will consider the smallest square region that fully contains the circle.
        Within it, we scan left-to-right, starting at the leftmost pixel until we reach
            the first pixel outside the circle after having entered the circle.
        This can be done by tracking if dist > r or not.
    */

    for (this_y = up_bound; this_y <= down_bound; this_y++) {
        in_circle = false;
        for (this_x = left_bound; this_x <= right_bound; this_x++) {
            this_dist_sq = (cx - this_x)*(cx - this_x) + (cy - this_y)*(cy - this_y);
            if (this_dist_sq <= radius*radius) {
                // inside/on circle now
                in_circle = true;
                // paint this pixel
                renderer_draw_pixel(framebuffer, this_x, this_y, colour);
            } else if (in_circle == false) {
                // still on left side, outside circle
                continue; // do nothing
            } else {
                // distance is greater than radius (outside circle) but 
                //      previous pixel was inside/on, meaning no more to paint on this row.
                break; // jump to next row
            }
        }
    }



}