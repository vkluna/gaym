#include "raylib.h"
#include "camera.h"

#define WIDTH 3840
#define HEIGHT 2160

int main(int argc, char* argv[]) {
	InitWindow(WIDTH, HEIGHT, "gaym");
	SetTargetFPS(60);

	Camera cam = InitCamera();

	// may be a good idea to put in a separate file later
	Model gun = LoadModel("assets/3d.glb");
	if (!IsModelValid(gun)) {
		TraceLog(LOG_WARNING, "gun failed to load");
	}

	const Vector3 gunPos =  { 0.25f, 2.0f, 3.5f };
	const Vector3 gunSize =  { 1, 1, 1 };

	Ray ray = { 0 };
	RayCollision collision = { 0 };

	BoundingBox bb = GetModelBoundingBox(gun);

	while (!WindowShouldClose()) {
		/* update */
		if (IsCursorHidden()) {
			// i think this gives wasd movement implicitly
			// TODO: disable that hoe
			UpdateCamera(&cam, CAMERA_FIRST_PERSON);
		}

		if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
			if (IsCursorHidden()) {
				EnableCursor();
			} else {
				DisableCursor();
			}
		}

		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			if (!collision.hit) {
				ray = GetScreenToWorldRay(GetMousePosition(), cam);
				collision = GetRayCollisionBox(ray,
						bb);
			} else {
				collision.hit = false;
			}
		}

		/* draw */
		BeginDrawing();
		ClearBackground(RAYWHITE);
		BeginMode3D(cam);

		DrawModelEx(gun, gunPos, (Vector3){ 0, 1, 0 }, 90.0f, gunSize, WHITE);
		DrawBoundingBox(bb, RED);

		EndMode3D();

		if (collision.hit) {
			DrawText("you hit the thing", 0, 430, 180, GRAY);
		}

		DrawFPS(10, 10);
		EndDrawing();
	}
	UnloadModel(gun);
	CloseWindow();
}
