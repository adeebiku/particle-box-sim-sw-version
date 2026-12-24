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
            for (int k = 0; k < CHUNK_MAX; ) {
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
    for (int i = 0; i < count; i++) {
        this = p_array[i];
        x_chunk = this.x / CHUNK_SIZE;
        y_chunk = this.y / CHUNK_SIZE;
        /////////// continue here
    }


}



void physics_cycle(struct Particle *p_array, int count, float dt, float gx, float gy) {
    /*
        Outline:
            - Organise particles by location into chunks
            - 
    */

    InitialiseChunks();
    ScanChunks(p_array, count);



}