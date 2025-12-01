#include "renderer.h"
#include "math.h"
#include "nds/arm9/input.h"
#include "nds/arm9/videoGL.h"
#include "camera.h"
#include <stdlib.h>
#include <stdio.h>

vec3 cubeVertices[8] = {
    {-1, -1, -1}, // 0: Bottom-left-back
    { 1, -1, -1}, // 1: Bottom-right-back
    {-1,  1, -1}, // 2: Top-left-back
    { 1,  1, -1}, // 3: Top-right-back
    {-1, -1,  1}, // 4: Bottom-left-front
    { 1, -1,  1}, // 5: Bottom-right-front
    {-1,  1,  1}, // 6: Top-left-front
    { 1,  1,  1}  // 7: Top-right-front
};

GameObjectPack pack;
GameObject object;

void createCube(Mesh* mesh) {
	mesh->vertices = malloc(8 * sizeof(vec3));
	for(int i = 0; i < 8; i++) {
		mesh->vertices[i].position.x = cubeVertices[i].x;
		mesh->vertices[i].position.y = cubeVertices[i].y;
		mesh->vertices[i].position.z = cubeVertices[i].z;
		mesh->vertices[i].normal.x = 0;
		mesh->vertices[i].normal.y = 0;
		mesh->vertices[i].normal.z = 1;
		mesh->vertices[i].color.x = i * 31;
		mesh->vertices[i].color.x = i * 31;
		mesh->vertices[i].color.x = i * 31;
	}
	mesh->vertexCount = 8;
}

void createModel(Model* model) {
	model->meshes = (Mesh*)malloc(sizeof(Mesh));
	createCube(&model->meshes[0]);
	model->meshCount = 1;
	model->totalVertexCount = model->meshes[0].vertexCount;
}

void createGameObject(GameObject* object) {
	createModel(&object->model);
	object->position = (vec3){0,0,0};
	object->rotation = (vec3){0,0,0};
	object->scale = (vec3){1,1,1};
}

void addGameObject(GameObject* obj, GameObjectPack* objPack) {
    if (!obj->inPack) {
        objPack->objects = realloc(objPack->objects, (objPack->objectCount + 1) * sizeof(GameObject*));
        if (!objPack->objects) {
            return;
        }
        objPack->objects[objPack->objectCount] = obj;
        obj->packID = objPack->objectCount;
        objPack->objectCount++;
        obj->inPack = true;
    }
}

Camera cam;

void initRenderer() {
	pack.objectCount = 0;
	cam.pitch = 0;
	cam.yaw = 0;
	cam.position = (vec3){0, 0, 0};
	createGameObject(&object);
	addGameObject(&object, &pack);
}

void handleCamera() {
	scanKeys();
	int held = keysHeld();
	
	if( held & KEY_LEFT) cam.yaw--;
	if( held & KEY_RIGHT) cam.yaw++;
	if( held & KEY_UP) cam.pitch++;
	if( held & KEY_DOWN) cam.pitch--;
	if( held & KEY_L) cam.position.z += .1;
	if( held & KEY_R) cam.position.z -= .1;

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(70, 256.0 / 192.0, 0.1, 10);
	glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE );

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glRotateY(cam.yaw);
	glRotateX(cam.pitch);
	glTranslatef(cam.position.x, cam.position.y, cam.position.z);


}

void render() {

	handleCamera();

	for(int i = 0; i < pack.objectCount; i++) {
		GameObject* obj = pack.objects[i];
		glRotateX(obj->rotation.x);
		glRotateY(obj->rotation.y);
		glRotateZ(obj->rotation.z);
		glTranslatef(obj->position.x, obj->position.y, obj->position.z);
		Model* model = &obj->model;
		for(int j = 0; j < model->meshCount; j++) {
			Mesh* mesh = &model->meshes[i];
			glBegin(GL_TRIANGLES);
			for(int k = 0; k < mesh->vertexCount; k++) {
				Vertex* vertex = &mesh->vertices[k];
				glColor3f(vertex->color.x, vertex->color.y, vertex->color.z);
				glNormal3f(vertex->normal.x, vertex->normal.y, vertex->normal.z);
				glVertex3f(vertex->position.x, vertex->position.y, vertex->position.z);
				printf("sdfjkdshflkd\n");
			}
			glEnd();
		}
	}
}
