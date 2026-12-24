#ifndef PHYSICS_H
#define PHYSICS_H

#include <stdint.h>

// SETTINGS: flip this between 1 or 0 to enable individually customisable radii and colour settings
#define USE_EXPANDED_PARTICLES 0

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
     * @brief x-component of velocity
     */
    float vx;
    /**
     * @brief y-component of velocity
     */
    float vy;
};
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
     * @brief x-component of velocity
     */
    float vx;
    /**
     * @brief y-component of velocity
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
 * @param gx The gravitational acceleration coefficient in the x-axis during this cycle
 * @param gy The gravitational acceleration coefficient in the y-axis during this cycle
 */ 
void physics_cycle(struct Particle *p_array, int count, float dt, float gx, float gy);

#endif // PHYSICS_H definition