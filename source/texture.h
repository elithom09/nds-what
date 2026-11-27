#pragma once

typedef struct Texture {
    int w;
    int h;
    int channels;
    void* data;
    int id;
} Texture;

void createTexture(Texture* tex, const char* path, int w, int h);
