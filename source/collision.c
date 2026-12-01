#include <fast_obj.h>
#include "models.h"
#include "nds/arm9/videoGL.h"

int findRoot(int* parent, int i) {
	while(parent[i] != i) {
		parent[i] = parent[parent[i]];
		i = parent[i];
	}
	return i;
}

void buildAABBs(Model* model, fastObjMesh* mesh) {
	int posCount = mesh->position_count;
	int* parent = (int*)malloc(posCount * sizeof(int));
	for(int i = 0; i < posCount; i++) parent[i] = i;

	//position indices that share a triangle
	for(int i = 0; i < model->indexCount; i += 3) {
		int a = findRoot(parent, mesh->indices[i + 0].p);
		int b = findRoot(parent, mesh->indices[i + 1].p);
		int c = findRoot(parent, mesh->indices[i + 2].p);
		if(a != b) parent[b] = a;
		if(a != c) parent[c] = a;
	}

	//build 1 aabb for every connected island
	AABB* tempBoxes = (AABB*)malloc(posCount * sizeof(AABB));
	int* rootToBox = (int*)malloc(posCount * sizeof(int));
	memset(rootToBox, -1, posCount * sizeof(int));

	int boxCount = 0;
	for(int i = 1; i < posCount; i++) {
		int root = findRoot(parent, i);
		int boxIndex = rootToBox[root];

		vec3 pt = {
			floattov16(mesh->positions[3 * i + 0] * MODEL_SCALE), 
			floattov16(mesh->positions[3 * i + 1] * MODEL_SCALE), 
			floattov16(mesh->positions[3 * i + 2] * MODEL_SCALE)
		};

		if(boxIndex == -1) {
			boxIndex = boxCount++;
			rootToBox[root] = boxIndex;
			tempBoxes[boxIndex].min = pt;
			tempBoxes[boxIndex].max = pt;
		} else {
			if(pt.x < tempBoxes[boxIndex].min.x) tempBoxes[boxIndex].min.x = pt.x;
			if(pt.y < tempBoxes[boxIndex].min.y) tempBoxes[boxIndex].min.y = pt.y;
			if(pt.z < tempBoxes[boxIndex].min.z) tempBoxes[boxIndex].min.z = pt.z;
			if(pt.x < tempBoxes[boxIndex].min.x) tempBoxes[boxIndex].min.x = pt.x;
			if(pt.y < tempBoxes[boxIndex].min.y) tempBoxes[boxIndex].min.y = pt.y;
			if(pt.z < tempBoxes[boxIndex].min.z) tempBoxes[boxIndex].min.z = pt.z;
		}
	}

	model->colliderCount = boxCount;
	model->colliders = (AABB*)realloc(tempBoxes, boxCount * sizeof(AABB));

	free(parent);
	free(rootToBox);
}
