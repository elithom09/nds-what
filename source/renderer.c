#include "renderer.h"
#include "math.h"
#include "nds/arm9/input.h"
#include "nds/arm9/math.h"
#include "nds/arm9/trig_lut.h"
#include "nds/arm9/video.h"
#include "nds/arm9/videoGL.h"
#include <nds.h>
#include <filesystem.h>
#include <fat.h>
#include "models.h"
#include "camera.h"
#include <stdlib.h>
#include <stdio.h>

/*
vec3 cubeVertices[8] = {
    {-1, -1, -1},
    { 1, -1, -1},
    {-1,  1, -1},
    { 1,  1, -1},
    {-1, -1,  1},
    { 1, -1,  1},
    {-1,  1,  1},
    { 1,  1,  1}
};

static const int cubeQuadIndices[24] = {
    4, 5, 7, 6,
    1, 0, 2, 3,
    0, 4, 6, 2,
    5, 1, 3, 7,
    6, 7, 3, 2,
    0, 1, 5, 4
};

static const vec3 faceColors[6] = {
    {1.0f, 0.2f, 0.2f},
    {0.2f, 1.0f, 0.2f},
    {0.2f, 0.4f, 1.0f},
    {1.0f, 1.0f, 0.2f},
    {0.2f, 1.0f, 1.0f},
    {1.0f, 0.2f, 1.0f} 
};

void createCube(Mesh* mesh) {
	mesh->vertices = (Vertex*)malloc(24 * sizeof(Vertex));
	for (int i = 0; i < 24; i++) {
        int cornerIdx = cubeQuadIndices[i];
        int faceIdx = i / 4;

        mesh->vertices[i].position = cubeVertices[cornerIdx];
        mesh->vertices[i].normal = (vec3){0.0f, 0.0f, 1.0f};
        mesh->vertices[i].color = faceColors[faceIdx];
    }
	mesh->vertexCount = 24;
}

void createModel(Model* model) {
	model->meshes = (Mesh*)malloc(sizeof(Mesh));
	createCube(&model->meshes[0]);
	model->meshCount = 1;
	model->totalVertexCount = model->meshes[0].vertexCount;
}

*/

GameObjectPack pack;
GameObject plane;
GameObject mario;

void createGameObject(GameObject* object, const char* modelPath, const char* texturePath, int tw, int th, vec3 pos, vec3 rot, vec3 scl) {
	createModel(&object->model, modelPath, texturePath, tw, th);
	object->position = (vec3){floattof32(pos.x), floattof32(pos.y), floattof32(pos.z)};
	object->rotation = (vec3){floattof32(rot.y), floattof32(rot.y), floattof32(rot.z)};
	object->scale = (vec3){floattof32(scl.x), floattof32(scl.y), floattof32(scl.z)};
	object->inPack = false;
	object->packID = -1;
}

void addGameObject(GameObject* obj, GameObjectPack* objPack) {
    if (!obj->inPack) {
        GameObject** resized = (GameObject**)realloc(objPack->objects, (objPack->objectCount + 1) * sizeof(GameObject*));
        if (!resized) {
            return;
        }
        objPack->objects = resized;
        objPack->objects[objPack->objectCount] = obj;
        obj->packID = objPack->objectCount;
        objPack->objectCount++;
        obj->inPack = true;
    }
}

Camera cam;

void initRenderer() {
	pack.objectCount = 0;
	pack.objects = NULL;
	cam.pitch = 0;
	cam.yaw = 0;
	cam.position = (vec3){0, 0, inttof32(-4)};

	glEnable(GL_TEXTURE_2D);

	if(!nitroFSInit(0)) {
		printf("failed to init nitrofs\n");
		while(1) swiWaitForVBlank();
	}

	createGameObject(&mario, "nitro:/mario.obj", "nitro:/mario.img.bin", 256, 256, (vec3){0, -2, 0}, (vec3){0, 0, 0}, (vec3){1, 1, 1});
	createGameObject(&plane, "nitro:/plane.obj", "nitro:/grass1.img.bin", 64, 64, (vec3){0, -4, 0}, (vec3){0, 0, 0}, (vec3){5, 1, 5});
	addGameObject(&plane, &pack);
	addGameObject(&mario, &pack);
}

int32_t speed = 240;
int8_t lookSpeed = 3;

void handleCamera() {
	scanKeys();
	int held = keysHeld();
	
	if( held & KEY_LEFT) cam.yaw -= lookSpeed;
	if( held & KEY_RIGHT) cam.yaw += lookSpeed;
	if( held & KEY_UP) cam.pitch -= lookSpeed;
	if( held & KEY_DOWN) cam.pitch += lookSpeed;

	s16 angle = degreesToAngle(cam.yaw);

	if(held & KEY_L) {
		cam.position.y += speed;
	}
	if(held & KEY_R) {
		cam.position.y -= speed;
	}

	if(held & KEY_X) { // W
		cam.position.x -= (sinLerp(angle) * speed) >> 12;
		cam.position.z += (cosLerp(angle) * speed) >> 12;
	}
	if(held & KEY_B) { // S
		cam.position.x += (sinLerp(angle) * speed) >> 12;
		cam.position.z -= (cosLerp(angle) * speed) >> 12;
	}

	if(held & KEY_Y) { // A
		cam.position.x -= (-cosLerp(angle) * speed) >> 12;
		cam.position.z += (sinLerp(angle) * speed) >> 12;
	}
	if(held & KEY_A) { // D
		cam.position.x += (-cosLerp(angle) * speed) >> 12;
		cam.position.z -= (sinLerp(angle) * speed) >> 12;
	}

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(70, 256.0 / 192.0, 0.1, 100);
	glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glRotateX(cam.pitch);
	glRotateY(cam.yaw);
	glTranslatef32(cam.position.x, cam.position.y, cam.position.z);

}

void render() {

	//printf("\rp: %i y: %i %f %f %f", cam.pitch, cam.yaw, f32tofloat(cam.position.x), f32tofloat(cam.position.y), f32tofloat(cam.position.z));
	//fflush(stdout);

	handleCamera();

	glPolyFmt(POLY_ALPHA(31) | POLY_CULL_BACK | POLY_FORMAT_LIGHT0);

	glLight(0, RGB15(31, 31, 31), floattov10(0.4f), floattov10(-0.8f), floattov10(-0.4f));

	glMaterialf(GL_AMBIENT, RGB15(10, 10, 10));
    glMaterialf(GL_DIFFUSE, RGB15(21, 21, 21));
    glMaterialf(GL_SPECULAR, RGB15(0, 0, 0));
    glMaterialf(GL_EMISSION, RGB15(0, 0, 0));


	for(int i = 0; i < pack.objectCount; i++) {
		GameObject* obj = pack.objects[i];

		glPushMatrix();
		glTranslatef32(obj->position.x, obj->position.y, obj->position.z);
		glRotateX(obj->rotation.x);
		glRotateY(obj->rotation.y);
		glRotateZ(obj->rotation.z);
		glScalef32(obj->scale.x, obj->scale.y, obj->scale.z);

		Model* mesh = &obj->model;
		glBindTexture(GL_TEXTURE_2D, mesh->texture.id);
		glColor3b(255, 255, 255);
		glBegin(GL_TRIANGLES);
		for(int k = 0; k < mesh->indexCount; k++) {
    		Vertex* vertex = &mesh->vertices[mesh->indices[k]];
			glTexCoord2t16(vertex->u, vertex->v);
			glNormal(NORMAL_PACK(vertex->nx, vertex->ny, vertex->nz));
    		glVertex3v16(vertex->x, vertex->y, vertex->z);
		}
		glEnd();
		glPopMatrix(1);
	}

	glFlush(0);

}
