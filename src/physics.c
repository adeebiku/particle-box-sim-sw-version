#include <math.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "physics.h"
#include "renderer.h" // to get SCREEN_H and SCREEN_W

/**
 * 3D Chunk array to store p_array indices of Particles
 */
int16_t chunk_ly [ (SCREEN_H / CHUNK_SIZE) + 1 ] [ (SCREEN_W / CHUNK_SIZE) + 1 ] [ CHUNK_MAX ];
/**
 * Overflow 1D array for indices of Particles when a chunk already has CHUNK_MAX particles stored
 */
int16_t chunk_overflow [CHUNK_OVERFLOW_MAX];


/**
 * Internal function to setup chunks array at the start of every physics cycle
 */
void InitialiseChunks() {
    for (int i = 0; i < (SCREEN_H / CHUNK_SIZE) + 1; i++) {
        for (int j = 0; j < (SCREEN_W / CHUNK_SIZE) + 1; j++) {
            for (int k = 0; k < CHUNK_MAX; k++) {
                chunk_ly[i][j][k] = -1;
            }
        }
    }
    for (int i = 0; i < CHUNK_OVERFLOW_MAX; i++) {
        chunk_overflow[i] = -1;
    }

}


void ScanChunks(struct Particle *p_array, int count) {
    int x_chunk, y_chunk;
    struct Particle this;
    bool placed;
    for (int i = 0; i < count; i++) {
        this = p_array[i];
        placed = false;
        
        x_chunk = (int)(this.x / CHUNK_SIZE);
        y_chunk = (int)(this.y / CHUNK_SIZE);

        // clamp
        x_chunk = (this.x < 0) ? 0 : ( (this.x >= SCREEN_W) ? (SCREEN_W/CHUNK_SIZE) : x_chunk );
        y_chunk = (this.y < 0) ? 0 : ( (this.y >= SCREEN_H) ? (SCREEN_H/CHUNK_SIZE) : y_chunk );

        for (int j = 0; j < CHUNK_MAX; j++) {
            // iterate through chunk to insert particle into first empty slot
            if (chunk_ly[y_chunk][x_chunk][j] == -1) {
                // empty slot so insert and move on to next particle (next iteration of i)
                chunk_ly[y_chunk][x_chunk][j] = i;
                placed = true;
                break;
            }
        }
        if (!placed) {
            for (int j = 0; j < CHUNK_OVERFLOW_MAX; j++) {
                if (chunk_overflow[j] == -1) {
                    chunk_overflow[j] = i;
                    placed = true;
                    break;
                }
            }
        }
        // check if still not placed (means even overflow array is full)
        if (!placed) {
            printf("ERROR in physics.c: Couldn't find slot to place Particle.");
            exit(1);
        }
    }
}


void GravMotion(struct Particle *p_array, int count, float dt, float gx, float gy) {
    float MAX_SPEED_SQ = MAX_SPEED*MAX_SPEED;
    float v;
    for (int i = 0; i < count; i++) {

        // Apply gravity (universally)
        p_array[i].vx += gx*dt;
        p_array[i].vy += gy*dt;
        if (p_array[i].vx*p_array[i].vx + p_array[i].vy*p_array[i].vy > MAX_SPEED_SQ) {
            // Means needs clamping
            v = sqrt(p_array[i].vx*p_array[i].vx + p_array[i].vy*p_array[i].vy);
            p_array[i].vx *= MAX_SPEED/v;
            p_array[i].vy *= MAX_SPEED/v;
        }

        // Apply motion/translations
        p_array[i].x += p_array[i].vx * dt;
        p_array[i].y += p_array[i].vy * dt;

        // Wall bouncing (w/ BOUNCE coefficient)
        if (p_array[i].x < 0 || p_array[i].x >= SCREEN_W) {
            // Bounce on left/right walls so vx flips, vy stays same
            p_array[i].vx *= -1 * BOUNCE;
        }
        if (p_array[i].y < 0 || p_array[i].y >= SCREEN_H) {
            // Bounce on top/bottom walls so vy flips, vx stays same
            p_array[i].vy *= -1 * BOUNCE;
        }


    }
}


void P2PMotion(struct Particle *p_array, int count, float dt) {
    
    // Iterate for each chunk
    int chunk_row, chunk_col;
    for (int i = 0; i < SCREEN_H*SCREEN_W/(CHUNK_SIZE*CHUNK_SIZE); i++) {
        // Going row-by-row
        // Only need to compare with particles of the 
        //  right, bottom-right, bottom, bottom-left chunks and this chunk itself
        chunk_col = i % (SCREEN_W/CHUNK_SIZE);
        chunk_row = i / SCREEN_W/CHUNK_SIZE;

        float dx, dy;
        float MIN_COLL_DIST_SQ = MIN_COLL_DIST*MIN_COLL_DIST;
        // Check other particles in this chunk
        for (int j = 0; j < CHUNK_MAX && chunk_ly[j] != -1; j++) {
            // j is the index of the first particle to consider
            for (int k = j+1; k < CHUNK_MAX && chunk_ly[k] != -1; k++) {
                // k is the index of a second particle to compare j to
                dx = p_array[(int)chunk_ly[j]].x - p_array[(int)chunk_ly[k]].x;
                dy = p_array[(int)chunk_ly[j]].y - p_array[(int)chunk_ly[k]].y;
                if (dx*dx + dy*dy < MIN_COLL_DIST_SQ) {
                    // Particles are close enough to consider to be colliding

                }
            }
        }
    }
}


void physics_cycle(struct Particle *p_array, int count, float dt, float gx, float gy) {
    /*
        Outline:
            - Organise particles by location into chunks
            - 
    */

    // Universal Gravitational Motion + Wall Bounces
    GravMotion(p_array, count, dt, gx, gy);

    // Chunk-based particle-particle bounces
    InitialiseChunks();
    ScanChunks(p_array, count);
    P2PMotion(p_array, count, dt);



}