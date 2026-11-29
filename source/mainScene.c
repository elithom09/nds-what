#include "nds/arm9/math.h"
#include "renderer.h"
#include "scenes.h"

static void initScene();
static void updateScene();
static void disposeScene();
Scene mainScene = {
    .init = initScene,
    .update = updateScene,
    .dispose = disposeScene
};

static GameObjectPack pack;
static GameObject plane;
static GameObject mario;
static Camera cam;

static void initScene() {
	
	mainScene.camera = &cam;

	cam.pitch = 0; cam.yaw = 0; cam.position = (vec3){0, 0, inttof32(-4)};

	createGameObject(&mario, "nitro:/mario.obj", "nitro:/mario.img.bin", 256, 256, (vec3){0, floattof32(-3.1), 0}, (vec3){0, 0, 0}, (vec3){floattof32(0.55), floattof32(0.55), floattof32(0.55)});
	createGameObject(&plane, "nitro:/plane.obj", "nitro:/grass1.img.bin", 64, 64, (vec3){0, floattof32(-4), 0}, (vec3){0, 0, 0}, (vec3){floattof32(5), floattof32(1), floattof32(5)});
	addGameObject(&plane, &pack);
	addGameObject(&mario, &pack);
	

}

static void updateScene() {

	handleCamera(&cam);
	render(&pack);

}

static void disposeScene() {

}
