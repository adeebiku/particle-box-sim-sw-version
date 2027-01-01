#include "renderer.h"
#include "physics.h"
#include <SDL2/SDL.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

uint64_t START_EPOCH; // initialised in InitialiseWindow()
uint16_t display_array[SCREEN_H*SCREEN_W];
SDL_Window *window;
SDL_Renderer *renderer;
SDL_Texture *texture;
bool running = true;
SDL_Event curr_event;
struct Particle Particles[MAX_PARTICLES];
int ParticleCount = 0;
float grav_x = 0;
float grav_y = GRAVITY;


void InitialiseParticles() {
    // Setup Particles array to be null
    for (int i = 0; i < MAX_PARTICLES; i++) {
        Particles[i].x = NAN; // marks that this particle element is null
    }

    // TEST VERSION: Add Particles
    for (int i = 0; i < 300; i++) {
        ParticleCount++;
        #if !USE_EXTENDED_PARTICLES
            Particles[i].x = (17*i)%(SCREEN_W-GLOBAL_RADIUS*2)+GLOBAL_RADIUS;
            Particles[i].y = (100)%(SCREEN_H-GLOBAL_RADIUS*2)+GLOBAL_RADIUS;
        #else
            Particles[i].x = (17*i)%(SCREEN_W-Particles[i].radius*2)+Particles[i].radius;
            Particles[i].y = (100)%(SCREEN_H-Particles[i].radius*2)+Particles[i].radius; 
        #endif
        Particles[i].vx = 200 - (((8 - ((7*7*7*i*i*i) % 17)) * ((int)sqrt(19*i) + 17) ) % 200);
        Particles[i].vy = 200 - (((13 - ((7*13*75*i*i*i) % 23)) * ((int)sqrt(61*i) + 53) ) % 200);
    }
}


void InitialiseWindow() {
    // Sets up global variables `window`, `renderer`, and `texture`

    START_EPOCH = SDL_GetPerformanceCounter();
    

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
        } else if (curr_event.type == SDL_KEYDOWN) {
            printf("grav_x: %f; grav_y: %f;\n", grav_x, grav_y);
            if (curr_event.key.keysym.sym == SDLK_DOWN) {
                if (grav_x == 0) {
                    // if gravity points up/down then point down
                    grav_y = GRAVITY;
                } else if (grav_y > 0.1) {
                    // if gravity points bottom-left/-right then point down
                    grav_x = 0;
                    grav_y = GRAVITY;
                } else if (grav_y < 0.1) {
                    // if gravity points top-left/-right then point bottom-left/-right
                    grav_y = GRAVITY / sqrt(2);
                } else {
                    // if gravity points left/right then point bottom-left/-right
                    grav_x /= sqrt(2);
                    grav_y = GRAVITY/sqrt(2);
                }
            } else if (curr_event.key.keysym.sym == SDLK_UP) {
                if (grav_x == 0) {
                    // if gravity points up/down then point up
                    grav_y = -GRAVITY;
                } else if (grav_y < -0.1) {
                    // if gravity points top-left/-right then point up
                    grav_x = 0;
                    grav_y = -GRAVITY;
                } else if (grav_y > 0.1) {
                    // if gravity points bottom-left/-right then point top-left/-right
                    grav_y = -GRAVITY / sqrt(2);
                } else {
                    // if gravity points left/right then point top-left/-right
                    grav_x /= sqrt(2);
                    grav_y = -GRAVITY/sqrt(2);
                }
            } else if (curr_event.key.keysym.sym == SDLK_LEFT) {
                if (grav_y == 0) {
                    // if gravity points left/right then point left
                    grav_x = -GRAVITY;
                } else if (grav_x < -0.1) {
                    // if gravity points bottom-/top-left then point straight left
                    grav_y = 0;
                    grav_x = -GRAVITY;
                } else if (grav_x > 0.1) {
                    // if gravity points bottom-/top-right then point bottom-/top-left
                    grav_x = -GRAVITY / sqrt(2);
                } else {
                    // if gravity points down/up then point bottom-/top-left respectively
                    grav_y /= sqrt(2);
                    grav_x = -GRAVITY/sqrt(2);
                }
            } else if (curr_event.key.keysym.sym == SDLK_RIGHT) {
                if (grav_y == 0) {
                    // if gravity points left/right then point right
                    grav_x = GRAVITY;
                } else if (grav_x < -0.1) {
                    // if gravity points bottom-/top-left then point bottom-/top-right
                    grav_x = GRAVITY / sqrt(2);
                } else if (grav_x > 0.1) {
                    // if gravity points bottom-/top-right then point straight right
                    grav_y = 0;
                    grav_x = GRAVITY;
                } else {
                    // if gravity points down/up then point bottom-/top-right respectively
                    grav_y /= sqrt(2);
                    grav_x = GRAVITY/sqrt(2);
                }
            }
        }
    }

    // Drawing
    renderer_clear(display_array, BLACK);
    //renderer_draw_particle(display_array, 100, 100, 40, WHITE);
    for (int i = 0; Particles[i].x != NAN && i < MAX_PARTICLES; i++) {
        #if USE_EXTENDED_PARTICLES
            renderer_draw_particle(display_array, Particles[i].x, Particles[i].y, Particles[i].radius, Particles[i].colour);
        #else
            renderer_draw_particle(display_array, Particles[i].x, Particles[i].y, GLOBAL_RADIUS, GLOBAL_COLOUR);
        #endif
    }
    

    // The actual window
    SDL_UpdateTexture(texture, NULL, display_array, SCREEN_W*sizeof(uint16_t));
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);



}

int main(int argc, char *argv[]) {
    
    InitialiseWindow();
    InitialiseParticles();

    uint64_t prev_time = SDL_GetPerformanceCounter(); // in ticks
    uint64_t this_time; // in ms
    uint32_t frame_wait_period = 1000 / MAX_FPS; // gives ms wait time

    while (running) {
        this_time = SDL_GetPerformanceCounter();
        FrameLoop();
        physics_cycle(
                    Particles, 
                    ParticleCount,
                    ( (float)(this_time - prev_time)/(SDL_GetPerformanceFrequency()) ), 
                    grav_x, 
                    grav_y
                );
        prev_time = this_time;
        // Wait
        SDL_Delay(frame_wait_period);
    }

    // running == false so time to quit
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();


    return 0;
}