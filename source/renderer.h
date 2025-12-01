#pragma once
#include "math.h"
#include <stdbool.h>

typedef struct Vertex {
    vec3 position;
	vec3 normal;
    vec3 color;
} Vertex;

typedef struct Mesh {
    Vertex* vertices;
    int vertexCount;
} Mesh;

typedef struct Model {
    Mesh* meshes;
    int meshCount;
    int totalVertexCount;
} Model;

typedef struct GameObject {
    Model model;
    vec3 position;
    vec3 rotation;
    vec3 scale;
    int packID;
    bool inPack;
} GameObject;

typedef struct GameObjectPack {
	GameObject** objects;
	int objectCount;
} GameObjectPack;

void initRenderer();
void render();
