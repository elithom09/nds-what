#include "math.h"
#include <uthash.h>
#include <stdbool.h>
#pragma once

typedef struct Vertex {
    vec3 position;
    vec2 texCoord;
	vec3 normal;
} Vertex;

typedef struct VertexKey {
	unsigned int p;
	unsigned int t;
	unsigned int n;
} VertexKey;

typedef struct VertexMapEntry {
    VertexKey vertexKey;
    uint16_t vertexIndex;
    UT_hash_handle hh;
} VertexMapEntry;

typedef struct Model {
	Vertex* vertices;
    int vertexCount;
	uint16_t* indices;
    int indexCount;
	//Texture* texture;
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

void createModel(Model* model, const char* path);//, Texture* texture);
