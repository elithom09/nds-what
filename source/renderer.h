#pragma once
#include "math.h"
#include "camera.h"
#include "models.h"
#include <stdbool.h>

void initRenderer();
void handleCamera(Camera* cam, GameObjectPack* pack);
void render(GameObjectPack* pack);
