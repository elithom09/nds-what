#include <string.h>
#define FAST_OBJ_IMPLEMENTATION
#include <fast_obj.h>
#include <uthash.h>
#include "models.h"

void createModel(Model* model, const char* path) {//, Texture* texture) {
    
    fastObjMesh* mesh = fast_obj_read(path);    

    if(!mesh) {
        printf("unable to find model %s\n", path);
        exit(1);
    }

	memset(model, 0, sizeof(Model));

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
            newVertex.position.x = mesh->positions[3 * key.p + 0];
            newVertex.position.y = mesh->positions[3 * key.p + 1];
            newVertex.position.z = mesh->positions[3 * key.p + 2];

            //if exported w/o texcoords or normals
            if (mesh->texcoord_count > 1) {
                newVertex.texCoord.x = mesh->texcoords[2 * key.t + 0];
                newVertex.texCoord.y = mesh->texcoords[2 * key.t + 1];
            } else {
                newVertex.texCoord = (vec2){0, 0};
            }

            if (mesh->normal_count > 1) {
                newVertex.normal.x = mesh->normals[3 * key.n + 0];
                newVertex.normal.y = mesh->normals[3 * key.n + 1];
                newVertex.normal.z = mesh->normals[3 * key.n + 2];
            } else {
                newVertex.normal = (vec3){0, 0, 1};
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

    //shrick vertex buffer to actual uniqueVertexCount
    model->vertexCount = uniqueVertexCount;
    if (uniqueVertexCount > 0) {
        Vertex* shrunk = (Vertex*)realloc(model->vertices, uniqueVertexCount * sizeof(Vertex));
        if (shrunk) {
            model->vertices = shrunk;
        }
    }

    fast_obj_destroy(mesh);
    //model->texture = *texture;
}

