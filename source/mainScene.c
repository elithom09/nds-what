#include "calico/gba/keypad.h"
#include "models.h"
#include "nds/arm9/math.h"
#include "nds/arm9/videoGL.h"
#include "renderer.h"
#include "math.h"
#include <stdio.h>
#include "scenes.h"
#include "texture.h"

static void initScene();
static void updateScene();
static void disposeScene();
Scene mainScene = {
    .init = initScene,
    .update = updateScene,
    .dispose = disposeScene
};

static GameObjectPack pack;
static GameObject ben;
static GameObject ceiling;
static GameObject walls;
static GameObject storeFloor;
static GameObject registers;
static GameObject shelves;

Texture basicColors;

static Camera cam;

static void initScene() {

	mainScene.camera = &cam;

	cam.pitch = 0; cam.yaw = 0; cam.position = (vec3){0, floattof32(-0.2), inttof32(0)};

	createTexture(&basicColors, "nitro:/hyvee/colors.img.bin", 8, 8);
	createGameObjectTexture(&registers, "nitro:/hyvee/Registers.obj", &basicColors, 8, 8, (vec3){0, 0, 0}, (vec3){0, 0, 0}, (vec3){inttof32(1), inttof32(1), inttof32(1)});

	createGameObject(&ceiling, "nitro:/hyvee/Ceiling.obj", "nitro:/hyvee/ceilingtile64.img.bin", 64, 64, 
			(vec3){floattof32(0), floattof32(0), floattof32(0)}, (vec3){0, floattof32(0), floattof32(0)}, (vec3){floattof32(1), floattof32(1), floattof32(1)});
	createGameObject(&walls, "nitro:/hyvee/Walls.obj", "nitro:/hyvee/bricks.img.bin", 64, 64, 
			(vec3){floattof32(0), floattof32(0), floattof32(0)}, (vec3){0, floattof32(0), floattof32(0)}, (vec3){floattof32(1), floattof32(1), floattof32(1)});
	createGameObject(&shelves, "nitro:/hyvee/Shelves.obj", "nitro:/hyvee/shelf.img.bin", 128, 128, 
			(vec3){floattof32(0), floattof32(0), floattof32(0)}, (vec3){0, floattof32(0), floattof32(0)}, (vec3){floattof32(1), floattof32(1), floattof32(1)});
	createGameObject(&storeFloor, "nitro:/hyvee/Floor.obj", "nitro:/hyvee/checker64.img.bin", 64, 64, 
			(vec3){floattof32(0), floattof32(0), floattof32(0)}, (vec3){0, floattof32(0), floattof32(0)}, (vec3){floattof32(1), floattof32(1), floattof32(1)});


	createGameObject(&ben, "nitro:/hyvee/ben.obj", "nitro:/hyvee/im-a-checker.img.bin", 128, 128, 
			(vec3){floattof32(-0.1), floattof32(0.15), floattof32(-0.3)}, (vec3){8192, floattof32(0), floattof32(0)}, (vec3){floattof32(0.5), floattof32(0.5), floattof32(0.5)});
	addGameObject(&ben, &pack);
	addGameObject(&ceiling, &pack);
	addGameObject(&storeFloor, &pack);
	addGameObject(&shelves, &pack);
	addGameObject(&walls, &pack);
	addGameObject(&registers, &pack);
	

}

static void updateScene() {

	printf("\r%i %i %i", cam.position.x, cam.position.y, cam.position.z);
	fflush(stdout);

	glLight(0, RGB15(20, 20, 20), floattov10(0.0f),   floattov10(-0.8f), floattov10(-0.6f));

	// Light 1: Back-Right (120°) -> shining down, left (-X), and forward (+Z)
	glLight(1, RGB15(20, 20, 20), floattov10(-0.52f), floattov10(-0.8f), floattov10(0.3f));

	// Light 2: Back-Left (240°) -> shining down, right (+X), and forward (+Z)
	glLight(2, RGB15(20, 20, 20), floattov10(0.52f),  floattov10(-0.8f), floattov10(0.3f));

	ben.rotation.z += 300;

	handleCamera(&cam);
	render(&pack);

}

static void disposeScene() {

}
