#include "raylib.h"
#include "camera.h"

#define WIDTH 1280
#define HEIGHT 720

int main(int argc, char* argv[]) {
	InitWindow(WIDTH, HEIGHT, "gaym");
	SetTargetFPS(60);

	Camera cam = InitCamera();
	DisableCursor();

	// may be a good idea to put in a separate file later
	Model gun = LoadModel("box/3d/3d.glb");
	if (!IsModelValid(gun)) {
		TraceLog(LOG_WARNING, "gun failed to load");
	}

	BoundingBox bb = GetModelBoundingBox(gun);
	TraceLog(LOG_INFO, "gun: meshes=%i mats=%i size=%.2f x %.2f x %.2f",
			gun.meshCount, gun.materialCount,
			bb.max.x - bb.min.x, bb.max.y - bb.min.y, bb.max.z - bb.min.z);

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(RAYWHITE);
		BeginMode3D(cam);
		DrawGrid(10, 1.0f);
		DrawModel(gun, (Vector3){0.0f, 1.0f, 0.0f}, 1.0f, RED);
		EndMode3D();
		EndDrawing();
	}
	UnloadModel(gun);
	CloseWindow();
}
