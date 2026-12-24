#ifndef RENDERER_H
#define RENDERER_H

#include <stdint.h>
#include <stddef.h>

// Same dimensions as future LilyGo AMOLED display's resolution
#define SCREEN_H 240
#define SCREEN_W 536

// Helper to convert normal 24-bit RGB to RGB565
#define RGB565(r, g, b) ((uint16_t)( (((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3) ))

// Basic Colours
#define BLACK RGB565(0,0,0)
#define WHITE RGB565(255, 255, 255)

// Actual Function Prototypes (from renderer.c)
/**
 * @brief Sets/Resets the whole screen to a single solid colour
 * 
 * @param framebuffer Pointer to the 16-bit RGB565 screen buffer array
 * @param colour RGB565 value to set the whole screen to
 * 
 * @return void
 */
void renderer_clear(uint16_t *framebuffer,
                    uint16_t colour);
/**
 * @brief Sets the colour of a single pixel, using the x and y positions of the pixel
 * 
 * @param framebuffer Pointer to the 16-bit RGB565 screen buffer array
 * @param x X-coordinate of the pixel (increases rightwards)
 * @param y Y-coordinate of the pixel (increases downwards)
 * @param colour RGB565 value to set the pixel to
 * 
 * @return void
 */
void renderer_draw_pixel(uint16_t *framebuffer,
                        int x,
                        int y,
                        uint16_t colour);
/**
 * @brief Draws a given particle(a solid circle), defined by its centre x and y positions, and its radius
 * 
 * @param framebuffer Pointer to the 16-bit RGB565 screen buffer array
 * @param cx X-coordinate of the centre
 * @param cy Y-coordinate of the centre
 * @param radius Radius of the particle
 * @param colour RGB565 colour of the particle
 * 
 * @return void
 */
void renderer_draw_particle(uint16_t *framebuffer,
                        int cx,
                        int cy,
                        int radius,
                        uint16_t colour);


#endif // ifndef RENDERER_H