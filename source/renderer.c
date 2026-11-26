#include "renderer.h"
#include "math.h"
#include "nds/arm9/input.h"
#include "nds/arm9/math.h"
#include "nds/arm9/trig_lut.h"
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
GameObject object;

void createGameObject(GameObject* object, const char* modelPath) {
	createModel(&object->model, modelPath);
	object->position = (vec3){0,0,0};
	object->rotation = (vec3){0,0,0};
	object->scale = (vec3){floattof32(0.1), floattof32(0.1), floattof32(0.1)};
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

	if(!fatInitDefault()) {
		printf("failed to init fat32\n");
		while(1) swiWaitForVBlank();
	}

	createGameObject(&object, "fat:/table.obj");
	addGameObject(&object, &pack);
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
	gluPerspective(70, 256.0 / 192.0, 0.1, 10);
	glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE );

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glRotateX(cam.pitch);
	glRotateY(cam.yaw);
	glTranslatef32(cam.position.x, cam.position.y, cam.position.z);


}

void render() {

	printf("\rp: %i y: %i pos: %i %i %i", cam.pitch, cam.yaw, cam.position.x, cam.position.y, cam.position.z);
	fflush(stdout);

	handleCamera();

	glPolyFmt(POLY_ALPHA(31) | POLY_CULL_BACK);

	for(int i = 0; i < pack.objectCount; i++) {
		GameObject* obj = pack.objects[i];

		glPushMatrix();
		glTranslatef32(obj->position.x, obj->position.y, obj->position.z);
		glRotateX(obj->rotation.x);
		glRotateY(obj->rotation.y);
		glRotateZ(obj->rotation.z);
		glScalef32(obj->scale.x, obj->scale.y, obj->scale.z);

		Model* mesh = &obj->model;
		glBegin(GL_TRIANGLES);
		glColor3b(0, 255, 255);
		for(int k = 0; k < mesh->indexCount; k++) {
    		Vertex* vertex = &mesh->vertices[mesh->indices[k]];
    		glVertex3v16(vertex->x, vertex->y, vertex->z);
		}
		glEnd();
		glPopMatrix(1);
	}

	glFlush(0);

}
