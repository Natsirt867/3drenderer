#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include "display.h"
#include "vector.h"
#include "mesh.h"
#include "triangle.h"
#include "array.h"

// Array of triangles that should be rendered frame by frame
triangle_t* triangles_to_render = NULL;

// Global variables for execution status and game loop
vec3_t camera_position = { 0, 0, 0 };
//vec3_t cube_rotation = { .x = 0, .y = 0, .z = 0};


float fov_factor = 640;


bool is_running = false;
int previous_frame_time = 0;

// Setup function to initialize variables and game objects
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

    // Loads the cube values in the mesh data structure
    //load_cube_mesh_data();
    //load_obj_file_data("./assets/cube.obj");
    load_obj_file_data("./assets/cube.obj");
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

/*
 * Function that receives a 3D vector and returns a 2D point
 */

vec2_t project(vec3_t point) {
    vec2_t projected_point = {
	.x = (fov_factor * point.x) / point.z, 
	.y = (fov_factor * point.y) / point.z
    };

    return projected_point;
}
// Loads the cube values in the mesh data structure}

void update(void){
    //while (!SDL_TICKS_PASSED(SDL_GetTicks(), previous_frame_time + FRAME_TARGET_TIME));
    int time_to_wait = FRAME_TARGET_TIME - (SDL_GetTicks() - previous_frame_time);
    
    if (time_to_wait > 0 && time_to_wait <= FRAME_TARGET_TIME) {
        SDL_Delay(time_to_wait);
    }

    previous_frame_time = SDL_GetTicks();

    // Initialize the array of triangles to render
    triangles_to_render = NULL;

    mesh.rotation.x += 0.01;
    mesh.rotation.y += 0.01; 
    mesh.rotation.z += 0.02;
    
    // Loop all triangle faces of our mesh
    int num_faces = array_length(mesh.faces);
    for (int i = 0; i < num_faces; i++) {
        face_t mesh_face = mesh.faces[i];
        
        vec3_t face_vertices[3];
        face_vertices[0] = mesh.vertices[mesh_face.a - 1];
        face_vertices[1] = mesh.vertices[mesh_face.b - 1];
        face_vertices[2] = mesh.vertices[mesh_face.c - 1];
    
        //triangle_t projected_triangle;

        vec3_t transformed_vertices[3];

        // Loop all three vertices of this current face and apply transformations
        for (int j = 0; j < 3; j++) {
            vec3_t transformed_vertex = face_vertices[j];
            
            transformed_vertex = vec3_rotate_x(transformed_vertex, mesh.rotation.x);
            transformed_vertex = vec3_rotate_y(transformed_vertex, mesh.rotation.y);
            transformed_vertex = vec3_rotate_z(transformed_vertex, mesh.rotation.z);

            // Translate the vertex (point) away from the camera (in z)
            transformed_vertex.z += 5;

            // Save the transformed vertex in the array of transformed vertices
            transformed_vertices[j] = transformed_vertex;
        }

        // TODO: Check backface culling
        vec3_t vector_a = transformed_vertices[0]; /*   A   */
        vec3_t vector_b = transformed_vertices[1]; /*  / \  */
        vec3_t vector_c = transformed_vertices[2]; /* C---B */

        // Get the vector subtraction of B-A and C-A
        vec3_t vector_ab = vec3_sub(vector_b, vector_a);
        vec3_t vector_ac = vec3_sub(vector_c, vector_a);

        // Compute the face normal (using cross product to find perpendicular)
        vec3_t normal = vec3_cross(vector_ab, vector_ac);
   
        // Normalize the face normal vector
        vec3_normalize(&normal);

        // Find the vector between a point in the triangle and the camera origin
        vec3_t camera_ray = vec3_sub(camera_position, vector_a);

        // Calculate how aligned the camera ray is with the face normal (using dot product)
        float dot_normal_camera = vec3_dot(normal, camera_ray);

        // If dot product is negative, continue and bypass this for-loop iteration
        // We do not want to push a face that has a negative dot product
        // This bypasses triangles that are looking away from the camera
        if (dot_normal_camera < 0) {
            continue;
        }

        triangle_t projected_triangle;

        // Loop all three vertices to perform projection
        for (int j = 0; j < 3; j++) {
            // Project the current vertex
            vec2_t projected_point = project(transformed_vertices[j]);
            
            // Scale and translate the projected points to the middle of the screen
            projected_point.x += (window_width / 2);
            projected_point.y += (window_height / 2);
            
            projected_triangle.points[j] = projected_point;
        }
    
        // Save the projected triangle in the array of triangles to render
        //triangles_to_render[i] = projected_triangle; 
        array_push(triangles_to_render, projected_triangle);
    }
}


void render(void){
    draw_grid();
    
    //Loop all projected points and render them
    int num_of_triangles = array_length(triangles_to_render);
    for (int i = 0; i < num_of_triangles; i++){
	    triangle_t triangle = triangles_to_render[i];

        /*
        // Draw vertex points
        draw_rect(triangle.points[0].x, triangle.points[0].y, 3, 3, 0xFFFFFF00);   
        draw_rect(triangle.points[1].x, triangle.points[1].y, 3, 3, 0xFFFFFF00);
        draw_rect(triangle.points[2].x, triangle.points[2].y, 3, 3, 0xFFFFFF00); 
        */

        // draw unfilled triangle
        draw_triangle(
                triangle.points[0].x, triangle.points[0].y, // Vertex A
                triangle.points[1].x, triangle.points[1].y, // Vertex B
                triangle.points[2].x, triangle.points[2].y, // Vertex C
                0xFF00FF00);

        /* my implementation
        draw_line(triangle.points[0].x, triangle.points[0].y, triangle.points[1].x, triangle.points[1].y, 0xFFFFFF00);
        draw_line(triangle.points[1].x, triangle.points[1].y, triangle.points[2].x, triangle.points[2].y, 0xFFFFFF00);
        draw_line(triangle.points[2].x, triangle.points[2].y, triangle.points[0].x, triangle.points[0].y, 0xFFFFFF00);
        */

    }       
    //draw_line(triangle.points[0].x, triangle.points[0].y, 25, 25);

    // draw_pixel(20, 20, 0xFFFFFF00);
    // draw_rect(300, 200, 300, 150, 0xFF998500);
    array_free(triangles_to_render);

    render_color_buffer();
    
    clear_color_buffer(0xFF000000);

    SDL_RenderPresent(renderer);
}

// Free memory that was dynamically allocated
void free_resources(void) {
    free(color_buffer);
    array_free(mesh.faces);
    array_free(mesh.vertices);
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
    free_resources();

    return 0;
}
