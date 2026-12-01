#include "models.h"
#include <fast_obj.h>
#pragma once

void buildAABBs(Model* model, fastObjMesh* mesh);
void resolveCollisions(vec3* playerPos, vec3 oldPos, GameObjectPack* pack);
bool checkAABB(vec3 aMin, vec3 aMax, vec3 bMin, vec3 bMax);
