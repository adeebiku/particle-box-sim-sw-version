#include "renderer.h"
#include "physics.h"
#include <SDL2/SDL.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

uint16_t display_array[SCREEN_H*SCREEN_W];
SDL_Window *window;
SDL_Renderer *renderer;
SDL_Texture *texture;
bool running = true;
SDL_Event curr_event;
struct Particle Particles[MAX_PARTICLES];
int ParticleCount = 0;

#if !USE_EXPANDED_PARTICLES
    uint16_t Global_Colour = WHITE;
    uint8_t Global_Radius = 20;
#endif


void InitialiseParticles() {
    // Setup Particles array to be null
    for (int i = 0; i < MAX_PARTICLES; i++) {
        Particles[i].x = NAN; // marks that this particle element is null
    }

    // TEST VERSION: Add Particles
    for (int i = 0; i < 5; i++) {
        ParticleCount++;
        Particles[i].x = 100*i;
        Particles[i].y = 100;
        Particles[i].vx = 200 - (((8 - ((7*7*7*i*i*i) % 17)) * ((int)sqrt(19*i) + 17) ) % 200);
        Particles[i].vy = 200 - (((13 - ((7*13*75*i*i*i) % 23)) * ((int)sqrt(61*i) + 53) ) % 200);
    }
}


void InitialiseWindow() {
    // Sets up global variables `window`, `renderer`, and `texture`

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL_Init failed, returned negative.");
        exit(1);
    } else {
        window = SDL_CreateWindow(
            "Particle Simulator",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            SCREEN_W,
            SCREEN_H,
            SDL_WINDOW_SHOWN
        );
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        texture = SDL_CreateTexture(
            renderer, 
            SDL_PIXELFORMAT_RGB565, 
            SDL_TEXTUREACCESS_STREAMING, 
            SCREEN_W, 
            SCREEN_H
        );

    }
}

void FrameLoop() {

    // Check for events first
    while (SDL_PollEvent(&curr_event)) {
        if (curr_event.type == SDL_QUIT) {
            running = false;
        }
    }

    // Drawing
    renderer_clear(display_array, BLACK);
    //renderer_draw_particle(display_array, 100, 100, 40, WHITE);
    for (int i = 0; Particles[i].x != NAN && i < MAX_PARTICLES; i++) {
        #if USE_EXTENDED_PARTICLES
            renderer_draw_particle(display_array, Particles[i].x, Particles[i].y, Particles[i].radius, Particles[i].colour);
        #else
            renderer_draw_particle(display_array, Particles[i].x, Particles[i].y, Global_Radius, Global_Colour);
        #endif
    }
    

    // The actual window
    SDL_UpdateTexture(texture, NULL, display_array, SCREEN_W*sizeof(uint16_t));
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);

    // Wait
    SDL_Delay(16);


}

int main(int argc, char *argv[]) {
    
    InitialiseWindow();
    InitialiseParticles();

    while (running) {
        FrameLoop();
        physics_cycle(Particles, ParticleCount, 0.016, 0, GRAVITY);
    }

    // running == false so time to quit
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();


    return 0;
}