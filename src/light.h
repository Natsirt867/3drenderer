#ifndef LIGHT_H
#define LIGHT_H

#include <stdint.h>
#include "vector.h"

typedef struct {
    vec3_t direction;
} light_t;

// main light of 3D application (global light)
extern light_t light;

uint32_t light_apply_intensity(uint32_t original_color, float percentage_factor); 

#endif
