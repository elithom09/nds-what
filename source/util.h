#include <stddef.h>
#pragma once

char* loadFileText(const char* path);
char* loadFileBinary(const char* path);
size_t getFileSize(const char* path);
size_t getTotalHeap();
size_t getUsedHeap();
size_t getFreeHeap();
