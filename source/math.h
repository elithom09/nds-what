#pragma once

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

typedef struct vec3 {
	int x;
	int y;
	int z;
} vec3;
typedef struct vec2 {
	int x;
	int y;
} vec2;

float toRadians(float deg);
