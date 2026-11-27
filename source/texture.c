#include "nds/interrupts.h"
#include <nds.h>
#include <stdio.h>
#include <nds/arm9/videoGL.h>
#include "texture.h"

void createTexture(Texture* tex, const char* path, int w, int h) {
    memset(tex, 0, sizeof(Texture));
	tex->w = w;
	tex->h = h;

   	FILE* file = fopen(path, "rb");
	if(!file) {
		printf("failed to open texture - %s\n", path);
		while(1) swiWaitForVBlank();
	}

	size_t size = w * h * sizeof(uint16_t);
	uint16_t* pixels = (uint16_t*)malloc(size);
	
	if(!pixels) {
		printf("out of memory loading %s\n", path);
		while(1) swiWaitForVBlank();
	}

	size_t read = fread(pixels, 1, size, file);
	fclose(file);

	DC_FlushRange(pixels, size);

    glGenTextures(1, &tex->id);
    glBindTexture(GL_TEXTURE_2D, tex->id);

	enum GL_TEXTURE_SIZE_ENUM texSize;

	switch(w) {
		case 8:
			texSize = TEXTURE_SIZE_8;
		case 32:
			texSize = TEXTURE_SIZE_32;
	}

    int ok = glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, TEXTURE_SIZE_256, TEXTURE_SIZE_256, 0, TEXGEN_OFF | GL_TEXTURE_WRAP_S | GL_TEXTURE_WRAP_T, pixels);

	//printf("tex %dx%d ok=%d id=%d\n", tex->w, tex->h, ok, tex->id);

    free(pixels);
}
