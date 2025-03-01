#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <SDL2/SDL.h>

bool is_running = false;

SDL_Window* window = NULL;
SDL_Renderer* renderer = NULL;

// Also known as frame buffer in other books, pointer to an array of color_buffer
uint32_t* color_buffer = NULL;
SDL_Texture* color_buffer_texture = NULL;

int window_width = 800;
int window_height = 600;

bool initialize_window(void) {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        fprintf(stderr, "Error initializing SDL.\n");
	return false;
	
    }

    // Use SDL to query what is the fullscreen max. width and height
    SDL_DisplayMode display_mode;
    SDL_GetCurrentDisplayMode(0, &display_mode);

    window_width = display_mode.w;
    window_height = display_mode.h;

    // Create a SDL window 
    window = SDL_CreateWindow(
	NULL,
	SDL_WINDOWPOS_CENTERED,
	SDL_WINDOWPOS_CENTERED,
	window_width,
	window_height,
	SDL_WINDOW_BORDERLESS
    );
    if (!window) {
	fprintf(stderr, "Error creating SDL window.\n");
	return false;
    } 
    
    // Create a SDL renderer 
    renderer = SDL_CreateRenderer(window, -1, 0);
    if (!renderer) {
	fprintf(stderr, "Error creating SDL error.\n");
	return false;
    }    
    SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN);
    

    return true;
}

   
  
    
//    SDL_RenderDrawLine(&render_grid, 100, 100, 300, 300);


void setup(void){
    // Allocates the memory in bytes required to hold for color_buffer, using sizeof to allocate the # of bytes required
    color_buffer = (uint32_t*) malloc(sizeof(uint32_t) * window_width * window_height);

    // Creating a SDL texture that is used to display the color buffer
    color_buffer_texture = SDL_CreateTexture(
	    renderer,
	    SDL_PIXELFORMAT_ARGB8888,
	    SDL_TEXTUREACCESS_STREAMING,
	    window_width,
	    window_height
	    );
}

void process_input(void){
    SDL_Event event;
    SDL_PollEvent(&event);
    
    switch (event.type) {
	case SDL_QUIT:
	    is_running = false;
	    break;
	case SDL_KEYDOWN:
	    if (event.key.keysym.sym == SDLK_ESCAPE)
		is_running = false;
	    break;
    }
}	
void update(void){
    //TODO
}

void render_color_buffer(void){
    SDL_UpdateTexture(
	    color_buffer_texture,
	    NULL,
	    color_buffer,
	    (int)(window_width * sizeof(uint32_t))
    );
    SDL_RenderCopy(renderer, color_buffer_texture, NULL, NULL);
}

void clear_color_buffer(uint32_t color){
    for (int y = 0; y < window_height; y++){
	for (int x = 0; x < window_width; x++){
	    color_buffer[(window_width * y) + x] = color;
	}
    }
}

void draw_rect(int x, int y, int width, int height, uint32_t color){
    for (int j = x; j <= x + width; j ++){
	for (int k = y; k <= y + height; k ++){
	   color_buffer[(window_width * j) + k] = color;
       }
    }
}

void draw_grid(void){
    for (int y = 0; y < window_height; y += 10){
	for (int x = 0; x < window_width; x += 10){
	    color_buffer[(window_width * y) + x ] = 0xFF133343;
	}
    }
}

void render(void){
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderClear(renderer);
   
    draw_grid();
    draw_rect(100, 200, 200, 400, 0xFF998500);
    render_color_buffer();
    clear_color_buffer(0xFF000000);

    SDL_RenderPresent(renderer);
}

void destroy_window(void){
    free(color_buffer);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}


int main(void) {    
    is_running = initialize_window();


    setup();

    while (is_running) {
	process_input();
	update();
	render();
    }

    destroy_window();


    return 0;
}
