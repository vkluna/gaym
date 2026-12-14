#include "raylib.h"
#include "camera.h"

#define WIDTH 1280
#define HEIGHT 720

int main(int argc, char* argv[]) {
	InitWindow(WIDTH, HEIGHT, "gaym");

	InitCamera();
	DisableCursor();

	SetTargetFPS(60);

	while (!WindowShouldClose()) {
		BeginDrawing();
	}
}
