
#include "nds/arm9/videoGL.h"
#include <nds.h>
#include <filesystem.h>
#include <stdio.h>
#include "renderer.h"
#include "scenes.h"

int main() {

	extern Scene mainScene;

	defaultExceptionHandler();

	lcdMainOnTop();

	consoleDemoInit();

	videoSetMode(MODE_0_3D);
	vramSetBankA(VRAM_A_LCD);
	vramSetBankB(VRAM_B_TEXTURE);
	vramSetBankC(VRAM_C_TEXTURE);

	if(!nitroFSInit(0)) {
		printf("failed to init nitrofs\n");
		while(1) swiWaitForVBlank();
	}

	glInit();

	glClearColor(1,1,1,31); // BG must be opaque for AA to work
	glClearDepth(0x7FFF);

	// Set our view port to be the same size as the screen
	glViewport(0,0,255,191);

	initRenderer();

	loadInitialScene(&mainScene);

	//main loop
	while (pmMainLoop()) {
		swiWaitForVBlank();
		while (GFX_STATUS & (1<<27)); // wait until the geometry engine is not busy
		mainScene.update();
	}

	mainScene.dispose();

	return 0;
}
