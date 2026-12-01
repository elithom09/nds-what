#include "nds/arm9/background.h"
#include "nds/arm9/video.h"
#include "nds/arm9/videoGL.h"
#include <nds.h>
#include <filesystem.h>
#include <stdio.h>
#include "nds/dma.h"
#include "renderer.h"
#include "util.h"
#include "scenes.h"

int main(int argc, char** argv) {

	extern Scene mainScene;

	defaultExceptionHandler();

	lcdMainOnTop();

	printf("nds thing\n\n");

	videoSetMode(MODE_0_3D);
	vramSetBankA(VRAM_A_LCD);
	vramSetBankB(VRAM_B_TEXTURE);
	vramSetBankC(VRAM_C_TEXTURE);
	vramSetBankD(VRAM_D_TEXTURE);

	videoSetModeSub(MODE_0_2D);
    vramSetBankH(VRAM_H_SUB_BG);

    consoleInit(NULL, 0, BgType_Text4bpp, BgSize_T_256x256, 15, 0, false, true);

	if (!nitroFSInit(NULL)) {
    	printf("failed to init nitrofs\n");
    	while (1) swiWaitForVBlank();
	}

	glInit();

	glClearColor(12,15,31,31); // BG must be opaque for AA to work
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
