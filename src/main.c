#include "renderer.h"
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
    renderer_draw_particle(display_array, 100, 100, 40, WHITE);

    // The actual window
    SDL_UpdateTexture(texture, NULL, display_array, SCREEN_W*sizeof(uint16_t));
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);

    // Wait
    SDL_Delay(16);


}

int main(int argc, char *argv[]) {

    printf("BLAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA\n\n\n\n");
    
    InitialiseWindow();

    while (running) {
        FrameLoop();
    }

    // running == false so time to quit
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();


    return 0;
}