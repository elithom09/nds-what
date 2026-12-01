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
			if(pt.x > tempBoxes[boxIndex].max.x) tempBoxes[boxIndex].max.x = pt.x;
			if(pt.y > tempBoxes[boxIndex].max.y) tempBoxes[boxIndex].max.y = pt.y;
			if(pt.z > tempBoxes[boxIndex].max.z) tempBoxes[boxIndex].max.z = pt.z;
		}
	}

	model->colliderCount = boxCount;
	model->colliders = (AABB*)realloc(tempBoxes, boxCount * sizeof(AABB));

	free(parent);
	free(rootToBox);
}

bool checkAABB(vec3 aMin, vec3 aMax, vec3 bMin, vec3 bMax) {
	return (aMin.x <= bMax.x && aMax.x >= bMin.x) && 
    (aMin.y <= bMax.y && aMax.y >= bMin.y) &&
    (aMin.z <= bMax.z && aMax.z >= bMin.z);
}

void resolveCollisions(vec3* playerPos, vec3 oldPos, GameObjectPack* pack) {
	const int32_t halfWidth = floattof32(0.35f * MODEL_SCALE);
	const int32_t eyeHeight = floattof32(1.0f * MODEL_SCALE);
	const int32_t headClear = floattof32(0.2f * MODEL_SCALE);

	for(int i = 0; i < pack->objectCount; i++) {
		GameObject* obj = pack->objects[i];
		Model* model = &obj->model;

		for(int j = 0; j < model->colliderCount; j++) {
			vec3 bMin = {
				model->colliders[j].min.x + obj->position.x,
				model->colliders[j].min.y + obj->position.y,
				model->colliders[j].min.z + obj->position.z
			};
			vec3 bMax = {
				model->colliders[j].max.x + obj->position.x,
				model->colliders[j].max.y + obj->position.y,
				model->colliders[j].max.z + obj->position.z
			};

			//x and z movement is separate so you don't get stuck on walls
			vec3 pMinX = {playerPos->x - halfWidth, oldPos.y - eyeHeight, oldPos.z - halfWidth};
			vec3 pMaxX = {playerPos->x + halfWidth, oldPos.y + headClear, oldPos.z + halfWidth};
			if(checkAABB(pMinX, pMaxX, bMin, bMax)) {
				playerPos->x = oldPos.x;
			}

			vec3 pMinZ = {playerPos->x - halfWidth, oldPos.y - eyeHeight, playerPos->z - halfWidth};
			vec3 pMaxZ = {playerPos->x + halfWidth, oldPos.y + headClear, playerPos->z + halfWidth};
			if(checkAABB(pMinZ, pMaxZ, bMin, bMax)) {
				playerPos->z = oldPos.z;
			}
		}
	}
}
