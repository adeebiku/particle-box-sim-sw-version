#ifndef PHYSICS_H
#define PHYSICS_H

#include <stdint.h>
#include "renderer.h"

///////////////////    S E T T I N G S    ///////////////////

/**
 * Flip this between 1 or 0 to enable individually customisable radii and colour settings
 */
#define USE_EXPANDED_PARTICLES 0
/**
 * Maximum number of particles that the particle array can store.
 */
#define MAX_PARTICLES 400
/**
 * Maximum frame rate cap
 */
#define MAX_FPS 60
/**
 * The overall constant for gravity; Is used with the current direction to calculate gx and gy for physics_process.
 */
#define GRAVITY 800.0f
/**
 * Constant to describe how well energy is conserved in collisions;
 */
#define ELASTICITY 0.7f
/**
 * Constant for maximum speed of particles in pixels/sec
 */
#define MAX_SPEED 400.0f
/**
 * Side length of each physics chunk (square).
 * NOTE: MUST BE BIGGER THAN MIN_COLL_DIST
 */
#define CHUNK_SIZE 48
/**
 * Number of rows of chunks
 */
#define N_CHUNK_ROWS (int)(SCREEN_H / CHUNK_SIZE + 1)
/**
 * Number of columns of chunks
 */
#define N_CHUNK_COLS (int)(SCREEN_W / CHUNK_SIZE + 1)
/**
 * Maximum number of particles stored in a given chunk before overflow space is used
 */
#define CHUNK_MAX (int)(0.7 * CHUNK_SIZE*CHUNK_SIZE / (GLOBAL_RADIUS*GLOBAL_RADIUS))
/**
 * Maximum number of particles that can be stored in overflow chunk
 */
#define CHUNK_OVERFLOW_MAX (int)(0.4 * MAX_PARTICLES)
/**
 * Minimum distance for particles to be considered not in collision
 * NOTE: Refers to minimum distance in a given collision, applied once per collision, not once per collision.
 *          i.e. particles collide when they are separated by MIN_COLL_DIST, not by 2*MIN_COLL_DIST
 */
#define MIN_COLL_DIST 0.1f


#if !USE_EXPANDED_PARTICLES
    /**
     * @brief A 16-byte simplified Particle
     * 
     * This version removes the colour and radius attributes for individual particles.
     */
    struct Particle {
        // Simplified particle; 16B per particle
        /**
         * @brief x-coordinate of Particle
         */
        float x;
        /**
         * @brief y-coordinate of Particle
         */
        float y;
        /**
         * @brief x-component of velocity (pixels/sec)
         */
        float vx;
        /**
         * @brief y-component of velocity (pixels/sec)
         */
        float vy;
    };
    #define GLOBAL_COLOUR WHITE
    #define GLOBAL_RADIUS (uint8_t)4
#else
    /**
     * @brief A 20-byte expanded Particle
     * 
     * This version includes the colour and radius attributes for individual particles.
     * 
     * NTS-B: Note that only 19 bytes are actually used. 1 extra byte of free data remains and 
     * can be used in the future.
     */
    struct Particle {
        // Expanded particle; 
        /**
         * @brief x-coordinate of Particle
         */
        float x;
        /**
         * @brief y-coordinate of Particle
         */
        float y;
        /**
         * @brief x-component of velocity (pixels/sec)
         */
        float vx;
        /**
         * @brief y-component of velocity (pixels/sec)
         */
        float vy;
        /**
         * @brief RGB565-representation colour of particle
         */
        uint16_t colour;
        /**
         * @brief radius of Particle in pixels
         */
        uint8_t radius;
        // NTS-B: Extra byte of struct-padding free to use here, since compiler likes multiples of 
        //        4 bytes. Ideally should find something to do with this free byte of Particle data.
    };
#endif


/**
 * @brief Actual physics cycle that runs regularly
 * 
 * Analyses all Particle objects in chunked regions and applies motion calculations 
 * to them based on dt, gx, and gy
 * 
 * @param p_array The array holding all the Particle objects
 * @param count The number of Particle objects in existence right now
 * @param dt Delta Time, the time elapsed in seconds since the last physics cycle
 * @param gx The gravitational acceleration coefficient (pixels/sec^2) in the x-axis during this cycle
 * @param gy The gravitational acceleration coefficient (pixels/sec^2) in the y-axis during this cycle
 */ 
void physics_cycle(struct Particle *p_array, int count, float dt, float gx, float gy);


#endif // PHYSICS_H definition