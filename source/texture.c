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

	fread(pixels, 1, size, file);
	fclose(file);

	DC_FlushRange(pixels, size);

    glGenTextures(1, &tex->id);
    glBindTexture(GL_TEXTURE_2D, tex->id);

	enum GL_TEXTURE_SIZE_ENUM texSize;

	switch(w) {
		case 8:
			texSize = TEXTURE_SIZE_8;
		case 16:
			texSize = TEXTURE_SIZE_16;
		case 32:
			texSize = TEXTURE_SIZE_32;
		case 64:
			texSize = TEXTURE_SIZE_64;
		case 128:
			texSize = TEXTURE_SIZE_128;
		case 256:
			texSize = TEXTURE_SIZE_256;
		case 512:
			texSize = TEXTURE_SIZE_512; 
		case 1024:
			texSize = TEXTURE_SIZE_1024;
		default:
			texSize = TEXTURE_SIZE_64;
	}

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texSize, texSize, 0, TEXGEN_OFF | GL_TEXTURE_WRAP_S | GL_TEXTURE_WRAP_T, pixels);

    free(pixels);
}
