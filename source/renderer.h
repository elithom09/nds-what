#pragma once
#include "math.h"
#include "camera.h"
#include "models.h"
#include <stdbool.h>

void initRenderer();
void handleCamera(Camera* cam);
void render(GameObjectPack* pack);
