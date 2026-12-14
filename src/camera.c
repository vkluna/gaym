#include "raylib.h"
#include "rcamera.h"

Camera InitCamera() {
	Camera c = { 0 };
	c.position = (Vector3){ 0.0f, 2.0f, 4.0f };

	// camera looking at (given) point
	c.target = (Vector3){ 0.0f, 2.0f, 0.0f };
	c.up = (Vector3){ 0.0f, 1.0f, 0.0f };
	c.fovy = 60.0f;
	c.projection = CAMERA_PERSPECTIVE;

	return c;
}
