#include <math.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "physics.h"
#include "renderer.h" // to get SCREEN_H and SCREEN_W

/**
 * 3D Chunk array to store p_array indices of Particles
 */
int16_t chunk_ly [ N_CHUNK_ROWS ] [ N_CHUNK_COLS ] [ CHUNK_MAX ];
/**
 * Overflow 1D array for indices of Particles when a chunk already has CHUNK_MAX particles stored
 */
int16_t chunk_overflow [CHUNK_OVERFLOW_MAX];


/**
 * Internal function to setup chunks array at the start of every physics cycle
 */
void InitialiseChunks() {
    for (int i = 0; i < N_CHUNK_ROWS; i++) {
        for (int j = 0; j < N_CHUNK_COLS; j++) {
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
        x_chunk = (this.x < 0) ? 0 : ( (this.x >= SCREEN_W) ? N_CHUNK_COLS-1 : x_chunk );
        y_chunk = (this.y < 0) ? 0 : ( (this.y >= SCREEN_H) ? N_CHUNK_ROWS-1 : y_chunk );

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


void GravMotion(struct Particle *p_array, int count, double dt, float gx, float gy) {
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

        #if USE_EXTENDED_PARTICLES
            float OFFSET = p_array[i].radius;
        #else
            float OFFSET = GLOBAL_RADIUS;
        #endif

        if (p_array[i].x < (0 + OFFSET)) {
            // Bounce on left wall so vx flips, vy stays same
            p_array[i].vx *= -1 * ELASTICITY;
            // clamp position to left wall
            p_array[i].x = (0 + OFFSET);

        } else if (p_array[i].x > (SCREEN_W - OFFSET)) {
            // Bounce on right wall so vx flips, vy stays same
            p_array[i].vx *= -1 * ELASTICITY;
            // clamp position to right wall
            p_array[i].x = (SCREEN_W - OFFSET);
        }

        if (p_array[i].y < (0 + OFFSET)) {
            // Bounce on top wall so vy flips, vx stays same
            p_array[i].vy *= -1 * ELASTICITY;
            // clamp position to top wall
            p_array[i].y = (0 + OFFSET);

        } else if (p_array[i].y > (SCREEN_H - OFFSET)) {
            // Bounce on bottom wall so vy flips, vx stays same
            p_array[i].vy *= -1 * ELASTICITY;
            // clamp position to bottom wall
            p_array[i].y = (SCREEN_H - OFFSET);
        }


    }
}


void subP2P_one_to_one(struct Particle *p_array, int index_1, int index_2) {
    float dx, dy, dd;
    float nx, ny; // normal collision vector values
    float overlap;
    float n_rel_vx, n_rel_vy; // normal relative velocity values
    float dot_product;

    float MIN_SEP;
    #if USE_EXPANDED_PARTICLES
        MIN_SEP = MIN_COLL_DIST + p_array[index_1].radius + p_array[index_2].radius;
    #else
        MIN_SEP = MIN_COLL_DIST + 2*GLOBAL_RADIUS;
    #endif

    dx = p_array[index_1].x - p_array[index_2].x;
    dy = p_array[index_1].y - p_array[index_2].y;
    dd = sqrtf(dx*dx + dy*dy);
    if (dd < MIN_SEP && dd > 0.001f) { // prevent divide by zero error later
        // Particles are close enough to consider to be colliding
        // So, nudge away from each other, and impact velocity
        nx = dx/dd; // normal collision vector
        ny = dy/dd; // normal collision vector
        overlap = MIN_SEP - dd;
        p_array[index_1].x += 0.5*overlap*nx;
        p_array[index_1].y += 0.5*overlap*ny;
        p_array[index_2].x -= 0.5*overlap*nx;
        p_array[index_2].y -= 0.5*overlap*ny;
        // and impact velocities:
        n_rel_vx = p_array[index_1].vx - p_array[index_2].vx;
        n_rel_vy = p_array[index_1].vy - p_array[index_2].vy;
        dot_product = n_rel_vx*nx + n_rel_vy*ny;
        if (dot_product >= 0) {
            // >= 0 means separating
            // particles already moving away so no response needed
            return;
        }
        // else, particles do need a response to move away from each other
        p_array[index_1].vx -= dot_product*nx*0.5*(1+ELASTICITY);
        p_array[index_1].vy -= dot_product*ny*0.5*(1+ELASTICITY);
        p_array[index_2].vx += dot_product*nx*0.5*(1+ELASTICITY);
        p_array[index_2].vy += dot_product*ny*0.5*(1+ELASTICITY);
        // collision effects on velocity complete.

    } 
}


void subP2P_one_to_all(struct Particle *p_array, int home_chunk, int search_chunk, int p1) {
    // home chunk details
    int hchunk_col = home_chunk % N_CHUNK_COLS;
    int hchunk_row = home_chunk / N_CHUNK_COLS;
    // search chunk details
    int schunk_col = search_chunk % N_CHUNK_COLS;
    int schunk_row = search_chunk / N_CHUNK_COLS;

    // Actual p_array indices of the two particles in question (second is iterated in loop)
    int p1_index = (int)chunk_ly[hchunk_row][hchunk_col][p1];
    int p2_index;

    int start = (home_chunk == search_chunk) ? p1+1 : 0;
    // if we're looking in the same chunk then we can/have to skip the particles up to p1
    for (int p2 = start; p2 < CHUNK_MAX && (int)chunk_ly[schunk_row][schunk_col][p2] != -1; p2++) {
        // k is the index of a second particle to compare p1 to
        p2_index = (int)chunk_ly[schunk_row][schunk_col][p2];
        subP2P_one_to_one(p_array, p1_index, p2_index);
    }
}


void P2PMotion(struct Particle *p_array, int count, float dt) {
    
    // Iterate for each chunk
    int chunk_row, chunk_col;
    for (int i = 0; i < (N_CHUNK_COLS)*(N_CHUNK_ROWS); i++) {
        // Going row-by-row
        // Only need to compare with particles of the 
        //  right, bottom-right, bottom, bottom-left chunks and this chunk itself
        chunk_col = i % N_CHUNK_COLS;
        chunk_row = i / N_CHUNK_COLS;

        
        //float MIN_COLL_DIST_SQ = MIN_COLL_DIST*MIN_COLL_DIST;
        for (int j = 0; j < CHUNK_MAX && chunk_ly[chunk_row][chunk_col][j] != -1; j++) {
            // j is the index of the first particle to consider

            // Check other particles in this same chunk
            subP2P_one_to_all(p_array, i, i, j);

            // Similarly, now check particles in other chunks 
            //      (right, bottom-right, bottom, bottom-left, and overflow)
            // Other 4 chunks are automatically checked because those chunks have 
            //      already checked this chunk.

            // right
            if (chunk_col < N_CHUNK_COLS-1) {
                subP2P_one_to_all(p_array, i, i+1, j);
            }
            // bottom-left
            if (chunk_col > 0 && chunk_row < N_CHUNK_ROWS-1) {
                subP2P_one_to_all(p_array, i, (i+N_CHUNK_COLS-1), j);
                // +N_CHUNK_COLS shifts to the next row ; -1 selects one chunk to the left
            }
            // bottom
            if (chunk_row < N_CHUNK_ROWS-1) {
                subP2P_one_to_all(p_array, i, (i+N_CHUNK_COLS), j);
            }
            // bottom_right
            if (chunk_row < N_CHUNK_ROWS-1 && chunk_col < N_CHUNK_COLS-1) {
                subP2P_one_to_all(p_array, i, (i+N_CHUNK_COLS+1), j);
                // +N_CHUNK_COLS shifts to the next row ; +1 selects one chunk to the right
            }

            // Special: Overflow Array (subP2P relies on chunk_ly so doesn't work here)

            // Actual p_array indices of the two particles in question (second is iterated in loop)
            int p1_index = (int)chunk_ly[chunk_row][chunk_col][j];
            int p2_index;
            
            for (int k = 0; k < CHUNK_OVERFLOW_MAX && chunk_overflow[k] != -1; k++) {
                // k is the chunk_overflow[] index of a second particle to compare j to
                p2_index = chunk_overflow[k];

                subP2P_one_to_one(p_array, p1_index, p2_index);
        
            }
        }
    }
}


void physics_cycle(struct Particle *p_array, int count, float dt, float gx, float gy) {
    /*
        Outline:
            - Apply motion effects that don't are largely fixed, like gravity and wall collisions
            - Organise particles by location into chunks
            - Check every pair of particles, see if they are colliding, then if they're
                approaching each other, then if they are, apply velocity effects to reflect their
                motion, causing a 'bounce' effect.
    */

    // Universal Gravitational Motion + Wall Bounces
    GravMotion(p_array, count, dt, gx, gy);

    // Chunk-based particle-particle bounces
    InitialiseChunks();
    ScanChunks(p_array, count);
    P2PMotion(p_array, count, dt);



}