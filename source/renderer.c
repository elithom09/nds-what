#include "renderer.h"
#include "math.h"
#include "nds/arm9/input.h"
#include "nds/arm9/math.h"
#include "nds/arm9/trig_lut.h"
#include "nds/arm9/video.h"
#include "nds/arm9/videoGL.h"
#include "collision.h"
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

int16_t maxLookSpeed = 175;
int16_t lookAccelSpeed = 15;
int16_t lookUpSpeed = 0;
int16_t lookDownSpeed = 0;
int16_t lookLeftSpeed = 0;
int16_t lookRightSpeed = 0;


int32_t maxSpeed = 120;
int16_t accel = 15;
int16_t verticalSpeed = 0;
int16_t forwardSpeed = 0;
int16_t rightSpeed = 0;

const int32_t groundY = 3200;
const int32_t jumpForce = 220;
const int32_t gravity = -14;

bool flying = false;

void setFlying(bool value) {
	flying = value;
}

void handleCamera(Camera* cam, GameObjectPack* pack) {
	scanKeys();
	int held = keysHeld();
	
	if( held & KEY_Y && lookLeftSpeed < maxLookSpeed) {
		lookLeftSpeed += lookAccelSpeed;
	}
	if( held & KEY_A && lookRightSpeed < maxLookSpeed) {
	   	lookRightSpeed += lookAccelSpeed;
	}
	if(!(held & KEY_Y) && lookLeftSpeed != 0) {
		lookLeftSpeed -= lookAccelSpeed;
	}
	if(!(held & KEY_A) && lookRightSpeed != 0) {
	   	lookRightSpeed -= lookAccelSpeed;
	}

	cam->yaw += lookRightSpeed;
	cam->yaw -= lookLeftSpeed;
	cam->pitch -= lookUpSpeed;
	cam->pitch += lookDownSpeed;

	s16 angle = cam->yaw;

	if(flying) {
		if(held & KEY_L) {
			cam->position.y -= 60;
		}
		if(held & KEY_R) {
			cam->position.y += 60;
		}
		if( held & KEY_X && lookUpSpeed < maxLookSpeed) {
			lookUpSpeed += lookAccelSpeed;
		}
		if( held & KEY_B && lookDownSpeed < maxLookSpeed) {
			lookDownSpeed += lookAccelSpeed;
		}
		if(!(held & KEY_X) && lookUpSpeed != 0) {
			lookUpSpeed -= lookAccelSpeed;
		}
		if(!(held & KEY_B) && lookDownSpeed != 0) {
			lookDownSpeed -= lookAccelSpeed;
		}
	} else {
		if ((held & KEY_B) && cam->position.y <= groundY) {
			verticalSpeed = jumpForce;
		}

		cam->position.y += verticalSpeed;
		if (cam->position.y > groundY) {
			verticalSpeed += gravity;
		} else {
			cam->position.y = groundY;
			verticalSpeed = 0;
		}
	}

	vec3 lastCamPos = cam->position;

	if (held & KEY_UP) {
    	forwardSpeed += accel;
    	if (forwardSpeed > maxSpeed) forwardSpeed = maxSpeed;
	} else if (held & KEY_DOWN) {
	    forwardSpeed -= accel;
    	if (forwardSpeed < -maxSpeed) forwardSpeed = -maxSpeed;
	} else {
    	if (forwardSpeed > accel) forwardSpeed -= accel;
	    else if (forwardSpeed < -accel) forwardSpeed += accel;
    	else forwardSpeed = 0;
	}

	if (held & KEY_RIGHT) {
    	rightSpeed += accel;
   		if (rightSpeed > maxSpeed) rightSpeed = maxSpeed;
	} else if (held & KEY_LEFT) {
    	rightSpeed -= accel;
    	if (rightSpeed < -maxSpeed) rightSpeed = -maxSpeed;
	} else {
    	if (rightSpeed > accel) rightSpeed -= accel;
    	else if (rightSpeed < -accel) rightSpeed += accel;
    	else rightSpeed = 0;
	}

	cam->position.x += (sinLerp(angle) * forwardSpeed) >> 12;
	cam->position.z -= (cosLerp(angle) * forwardSpeed) >> 12;

	cam->position.x -= (-cosLerp(angle) * rightSpeed) >> 12;
	cam->position.z += (sinLerp(angle) * rightSpeed) >> 12;

	if(!flying) resolveCollisions(&cam->position, lastCamPos, pack);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(70, 256.0 / 192.0, 0.01, 100);
	glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glRotateXi(cam->pitch);
	glRotateYi(cam->yaw);
	glTranslatef32(-cam->position.x, -cam->position.y, -cam->position.z);

}

void render(GameObjectPack* pack) {

	//printf("\rp: %i y: %i %f %f %f", cam.pitch, cam.yaw, f32tofloat(cam.position.x), f32tofloat(cam.position.y), f32tofloat(cam.position.z));
	//fflush(stdout);

	glPolyFmt(POLY_ALPHA(31) | POLY_CULL_BACK | POLY_FORMAT_LIGHT0 | POLY_FORMAT_LIGHT1 | POLY_FORMAT_LIGHT2);

	glMaterialf(GL_AMBIENT, RGB15(10, 10, 10));
    glMaterialf(GL_DIFFUSE, RGB15(21, 21, 21));
    glMaterialf(GL_SPECULAR, RGB15(0, 0, 0));
    glMaterialf(GL_EMISSION, RGB15(0, 0, 0));


	for(int i = 0; i < pack->objectCount; i++) {
		GameObject* obj = pack->objects[i];

		glPushMatrix();
		glTranslatef32(obj->position.x, obj->position.y, obj->position.z);
		glRotateXi(obj->rotation.x);
		glRotateYi(obj->rotation.y);
		glRotateZi(obj->rotation.z);
		glScalef32(obj->scale.x, obj->scale.y, obj->scale.z);

		Model* mesh = &obj->model;
		glBindTexture(GL_TEXTURE_2D, mesh->texture.id);
		glColor3b(0, 0, 0);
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
