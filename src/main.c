#include <stdio.h>
#include <stdbool.h>
#include <SDL2/SDL.h>

SDL_Window* window = SDL_CreateWindow();

bool initialize_window(void) {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
	fprintf(stderr, "Error initializing SDL.\n");
	return false;
	
    }
    
    SDL_Window* window = SDL_CreateWindow();
    
    // TODO: Create a SDL renderer
    return true;
}

int main(void) {

    initialize_window();

    return 0;
}
