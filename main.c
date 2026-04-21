#include <raylib.h>
#include <raymath.h>
#include <stddef.h>
#include <stdio.h>

#define WIDTH     800
#define HEIGHT    600
#define FPS       60
#define MARG_TOP  200
#define GRAVITY   600
#define SIM_ITERS 200
#define SPR1_LEN  200
#define SPR2_LEN  130
#define SPR1_K    0.04f
#define SPR2_K    0.03f
#define SPR_RAD   12

Vector2 spring_force(Vector2 a, Vector2 b, float len, float k) {
	float d = len - Vector2Distance(a, b);
	Vector2 dir = Vector2Subtract(b, a);
	return Vector2Scale(dir, d);
}

int main() {
	Vector2 a = {WIDTH / 2, MARG_TOP};
	Vector2 b = {WIDTH / 2 - SPR1_LEN, MARG_TOP};
	Vector2 c = {b.x - SPR2_LEN, MARG_TOP};
	Vector2 bv = {0}, cv = {0};

	InitWindow(WIDTH, HEIGHT, "Double pendulum");
	SetTargetFPS(FPS);

	while (!WindowShouldClose()) {
		for (size_t i = 0; i < SIM_ITERS; i++) {
			float dt = GetFrameTime()/SIM_ITERS;
			bv = Vector2Add(bv, spring_force(a, b, SPR1_LEN, SPR1_K));
			cv = Vector2Add(cv, spring_force(b, c, SPR2_LEN, SPR2_K));
			bv = Vector2Add(bv, spring_force(c, b, SPR2_LEN, SPR2_K));

			bv.y += GRAVITY * dt;
			cv.y += GRAVITY * dt;

			b = Vector2Add(b, Vector2Scale(bv, dt));
			c = Vector2Add(c, Vector2Scale(cv, dt));
		}

		BeginDrawing();
		ClearBackground(BLACK);
		DrawLineEx(a, b, SPR_RAD*2, WHITE);
		DrawLineEx(b, c, SPR_RAD*2, WHITE);
		DrawCircleV(a, SPR_RAD+5, GRAY);
		DrawCircleV(b, SPR_RAD+5, GRAY);
		DrawCircleV(c, SPR_RAD+5, GRAY);
		EndDrawing();
	}

	CloseWindow();
	return 0;
}
