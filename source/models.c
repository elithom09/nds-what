#include "nds/arm9/videoGL.h"
#include "texture.h"
#include "collision.h"
#include <string.h>
#define FAST_OBJ_IMPLEMENTATION
#include <fast_obj.h>
#include <uthash.h>
#include "models.h"

void createModel(Model* model, const char* path, int tw, int th) {

	memset(model, 0, sizeof(Model));
    
    fastObjMesh* mesh = fast_obj_read(path);    

    if(!mesh) {
        printf("unable to find model %s\n", path);
        while(1);
    }

    model->indexCount = mesh->index_count;
    model->vertices = (Vertex*)malloc(mesh->index_count * sizeof(Vertex));
    model->indices = (uint16_t*)malloc(model->indexCount * sizeof(uint16_t));

	if (!model->vertices || !model->indices) {
        printf("out of memory - %s\n", path);
        fast_obj_destroy(mesh);
        while(1);
    }

    VertexMapEntry* vertexMap = NULL;
    int uniqueVertexCount = 0;

    for (int i = 0; i < model->indexCount; i++) {
        VertexKey key;
        memset(&key, 0, sizeof(VertexKey));
        key.p = mesh->indices[i].p;
        key.t = mesh->indices[i].t;
        key.n = mesh->indices[i].n;

        VertexMapEntry* entry = NULL;
        HASH_FIND(hh, vertexMap, &key, sizeof(VertexKey), entry);

       if (!entry) {
            Vertex newVertex;
			newVertex.x = floattov16(mesh->positions[3 * key.p + 0] * MODEL_SCALE);
			newVertex.y = floattov16(mesh->positions[3 * key.p + 1] * MODEL_SCALE);
			newVertex.z = floattov16(mesh->positions[3 * key.p + 2] * MODEL_SCALE);

			float u = mesh->texcoords[2 * key.t + 0];
			float v = 1.0f - mesh->texcoords[2 * key.t + 1];

			newVertex.u = floattot16(u * tw);
			newVertex.v = floattot16(v * th);

            if (mesh->normal_count > 1) {
                newVertex.nx = floattov10(mesh->normals[3 * key.n + 0]);
                newVertex.ny = floattov10(mesh->normals[3 * key.n + 1]);
                newVertex.nz = floattov10(mesh->normals[3 * key.n + 2]);
            } else {
				newVertex.nx = 0;
				newVertex.ny = 0;
				newVertex.nz = floattov10(1);
            }

            model->vertices[uniqueVertexCount] = newVertex;

            entry = (VertexMapEntry*)malloc(sizeof(VertexMapEntry));
            entry->vertexKey = key;
            entry->vertexIndex = uniqueVertexCount;
            HASH_ADD(hh, vertexMap, vertexKey, sizeof(VertexKey), entry);

            model->indices[i] = uniqueVertexCount;
            uniqueVertexCount++;
        } else {
            model->indices[i] = entry->vertexIndex;
        }
    }

    VertexMapEntry *currentEntry, *tmp;
    HASH_ITER(hh, vertexMap, currentEntry, tmp) {
        HASH_DEL(vertexMap, currentEntry);
        free(currentEntry);
    }

    //shrink vertex buffer to actual uniqueVertexCount
    model->vertexCount = uniqueVertexCount;
    if (uniqueVertexCount > 0) {
        Vertex* shrunk = (Vertex*)realloc(model->vertices, uniqueVertexCount * sizeof(Vertex));
        if (shrunk) {
            model->vertices = shrunk;
        }
    }

	buildAABBs(model, mesh);

    fast_obj_destroy(mesh);
}

void createGameObject(GameObject* object, const char* modelPath, const char* texturePath, int tw, int th, vec3 pos, vec3 rot, vec3 scl) {
	createModel(&object->model, modelPath, tw, th);
	createTexture(&object->model.texture, texturePath, tw, th);
	object->position = (vec3){pos.x, pos.y, pos.z};
	object->rotation = (vec3){rot.x, rot.y, rot.z};
	object->scale = (vec3){scl.x, scl.y, scl.z};
	object->inPack = false;
	object->packID = -1;
}

void createGameObjectTexture(GameObject* object, const char* modelPath, Texture* tex, int tw, int th, vec3 pos, vec3 rot, vec3 scl) {
	createModel(&object->model, modelPath, tw, th);
	object->model.texture.id = tex->id;
	object->model.texture.w = tex->w;
	object->model.texture.h = tex->h;
	object->model.texture.channels = tex->channels;
	object->position = (vec3){pos.x, pos.y, pos.z};
	object->rotation = (vec3){rot.x, rot.y, rot.z};
	object->scale = (vec3){scl.x, scl.y, scl.z};
	object->inPack = false;
	object->packID = -1;
}

void addGameObject(GameObject* obj, GameObjectPack* objPack) {
    if (!obj->inPack) {
        GameObject** resized = (GameObject**)realloc(objPack->objects, (objPack->objectCount + 1) * sizeof(GameObject*));
        if (!resized) {
            return;
        }
        objPack->objects = resized;
        objPack->objects[objPack->objectCount] = obj;
        obj->packID = objPack->objectCount;
        objPack->objectCount++;
        obj->inPack = true;
    }
}

