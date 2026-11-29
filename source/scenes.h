#include "camera.h"
#include "models.h"
#include "math.h"
#pragma once

typedef struct Scene {
    void (*init)();
    void (*update)();
    void (*dispose)();
    Camera* camera;
    GameObjectPack* objPack;
} Scene;

void loadInitialScene(Scene* scene);
Scene* getCurrentScene();
