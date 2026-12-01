#include "nds/interrupts.h"
#include "nds/system.h"
#include <malloc.h>
#include <stddef.h>
#include <stdio.h>
#include <nds.h>

char* loadFileText(const char* path) {
	FILE* file = fopen(path, "r");
	if(!file) {
		printf("failed to open file - %s\n", path);
		while(1) swiWaitForVBlank();
	}

	fseek(file, 0, SEEK_END);
	size_t fileSize = ftell(file);
	rewind(file);
	
	char* data = (char*)malloc(fileSize);

	fread(data, 1, fileSize, file);
	if(!data) {
		printf("failed to read bytes from %s\n", path);
		while(1) swiWaitForVBlank();
	}
	fclose(file);

	return data;
}

size_t getFileSize(const char* path) {
	FILE* file = fopen(path, "rb");
	if(!file) {
		printf("failed to open file - %s\n", path);
		while(1) swiWaitForVBlank();
	}

	fseek(file, 0, SEEK_END);
	size_t size = ftell(file);
	rewind(file);

	fclose(file);
	
	return size;
}

char* loadFileBinary(const char* path) {
	FILE* file = fopen(path, "rb");
	if(!file) {
		printf("failed to open file - %s\n", path);
		while(1) swiWaitForVBlank();
	}

	fseek(file, 0, SEEK_END);
	size_t fileSize = ftell(file);
	rewind(file);
	
	char* data = (char*)malloc(fileSize);

	fread(data, 1, fileSize, file);
	fclose(file);

	return data;
}
