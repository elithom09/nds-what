#include "scenes.h"

Scene* currentScene = NULL;

void loadInitialScene(Scene* scene) {
    currentScene = scene;
    currentScene->init();
}

void switchScene(Scene* newScene) {
	currentScene->dispose();
	currentScene = newScene;
	newScene->init();
}

Scene* getCurrentScene() {
    return currentScene;
}
