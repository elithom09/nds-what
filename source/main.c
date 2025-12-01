/*---------------------------------------------------------------------------------

	Box test to demonstrate 3D bounding box es.  also shows the effect of culling and
	clipping on vertex usage
*--------------------------------------------------------------------------------*/


#include "nds/arm9/videoGL.h"
#include <nds.h>

#include "math.h"
#include "renderer.h"

#include <stdio.h>


int main() {

	defaultExceptionHandler();

	lcdMainOnTop();

	consoleDemoInit();

	videoSetMode(MODE_0_3D);

	glInit();

	glClearColor(1,1,1,31); // BG must be opaque for AA to work
	glClearDepth(0x7FFF);

	// Set our view port to be the same size as the screen
	glViewport(0,0,255,191);

	initRenderer();

	printf("\x1b[10;0HPress A to change culling");
	printf("\n\nPress B to change Ortho vs Persp");
	printf("\nLeft/Right/Up/Down to rotate");
	printf("\nPress L and R to zoom");
	printf("\nTouch screen to rotate cube");

	//main loop
	while (pmMainLoop()) {
		render();
		swiWaitForVBlank();
		while (GFX_STATUS & (1<<27)); // wait until the geometry engine is not busy
		glFlush(0);
	}

	return 0;
}
