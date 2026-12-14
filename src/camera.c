#include "raylib.h"
#include "rcamera.h"

/// A body
typedef struct {
	Vector3 position;
	// add velocity & dir only if we add movement
} Entity;

// NOTE: UpdateCameraFPS(&cam) should be called after this
// it calls some more stuff apparently
Camera InitCamera() {
	Camera c = { 0 };
	c.position = (Vector3){
		0.0f, 0.0f, -10.0f
	};

	// camera looking at (given) point
	c.target = (Vector3){ 0.0f, 0.0f, 90.0f };
	c.up = (Vector3){ 0.0f, 1.0f, 0.0f };
	c.fovy = 45.0f;
	c.projection = CAMERA_PERSPECTIVE;

	return c;
}
