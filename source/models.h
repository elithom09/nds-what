#include "math.h"
#include "texture.h"
#include <uthash.h>
#include <stdbool.h>
#include <nds.h>
#pragma once

#define MODEL_SCALE 0.5

typedef struct AABB {
	vec3 min;
	vec3 max;
} AABB;

typedef struct Vertex {
    v16 x, y, z;
    t16 u, v;
    v10 nx, ny, nz;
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
	Texture texture;
	AABB* colliders;
	int colliderCount;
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

void createModel(Model* model, const char* path, int tw, int th);
void createGameObject(GameObject* object, const char* modelPath, const char* texturePath, int tw, int th, vec3 pos, vec3 rot, vec3 scl);
void createGameObjectTexture(GameObject* object, const char* modelPath, Texture* tex, int tw, int th, vec3 pos, vec3 rot, vec3 scl);
void addGameObject(GameObject* obj, GameObjectPack* objPack);
