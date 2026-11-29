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

void initRenderer() {

	glEnable(GL_TEXTURE_2D);

}

int32_t speed = 240;
int8_t lookSpeed = 3;

void handleCamera(Camera* cam) {
	scanKeys();
	int held = keysHeld();
	
	if( held & KEY_LEFT) cam->yaw -= lookSpeed;
	if( held & KEY_RIGHT) cam->yaw += lookSpeed;
	if( held & KEY_UP) cam->pitch -= lookSpeed;
	if( held & KEY_DOWN) cam->pitch += lookSpeed;

	s16 angle = degreesToAngle(cam->yaw);

	if(held & KEY_L) {
		cam->position.y += speed;
	}
	if(held & KEY_R) {
		cam->position.y -= speed;
	}

	if(held & KEY_X) { // W
		cam->position.x -= (sinLerp(angle) * speed) >> 12;
		cam->position.z += (cosLerp(angle) * speed) >> 12;
	}
	if(held & KEY_B) { // S
		cam->position.x += (sinLerp(angle) * speed) >> 12;
		cam->position.z -= (cosLerp(angle) * speed) >> 12;
	}

	if(held & KEY_Y) { // A
		cam->position.x -= (-cosLerp(angle) * speed) >> 12;
		cam->position.z += (sinLerp(angle) * speed) >> 12;
	}
	if(held & KEY_A) { // D
		cam->position.x += (-cosLerp(angle) * speed) >> 12;
		cam->position.z -= (sinLerp(angle) * speed) >> 12;
	}

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(70, 256.0 / 192.0, 0.1, 100);
	glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glRotateX(cam->pitch);
	glRotateY(cam->yaw);
	glTranslatef32(cam->position.x, cam->position.y, cam->position.z);

}

void render(GameObjectPack* pack) {

	//printf("\rp: %i y: %i %f %f %f", cam.pitch, cam.yaw, f32tofloat(cam.position.x), f32tofloat(cam.position.y), f32tofloat(cam.position.z));
	//fflush(stdout);

	glPolyFmt(POLY_ALPHA(31) | POLY_CULL_BACK | POLY_FORMAT_LIGHT0);

	glLight(0, RGB15(31, 31, 31), floattov10(0.4f), floattov10(-0.8f), floattov10(-0.4f));

	glMaterialf(GL_AMBIENT, RGB15(10, 10, 10));
    glMaterialf(GL_DIFFUSE, RGB15(21, 21, 21));
    glMaterialf(GL_SPECULAR, RGB15(0, 0, 0));
    glMaterialf(GL_EMISSION, RGB15(0, 0, 0));


	for(int i = 0; i < pack->objectCount; i++) {
		GameObject* obj = pack->objects[i];

		glPushMatrix();
		glTranslatef32(obj->position.x, obj->position.y, obj->position.z);
		glRotateX(obj->rotation.x);
		glRotateY(obj->rotation.y);
		glRotateZ(obj->rotation.z);
		glScalef32(obj->scale.x, obj->scale.y, obj->scale.z);

		Model* mesh = &obj->model;
		glBindTexture(GL_TEXTURE_2D, mesh->texture.id);
		//glColor3b(255, 255, 255);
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
