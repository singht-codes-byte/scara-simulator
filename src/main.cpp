#include "raylib.h"
#include "AppState.h"
#include "ScaraArm.h"
#include "Trajectory.h"
#include "WorkArea.h"
#include "RunMode.h"
#include "IdleMode.h"
#include "RecordMode.h"

int main()
{
	AppState state;

	InitWindow(1024, 768, "SCARA Simulator");
	SetTargetFPS(60);

	Vector2 origin{(float)GetScreenWidth() / 2, (float)GetScreenHeight() / 2};
	ScaraArm arm(200, 120, 40, origin);
	Trajectory trajectory;

	WorkArea background;

	auto idleMode = std::make_unique<IdleMode>();
	auto runMode = std::make_unique<RunMode>(trajectory, arm, background);
	auto recordMode = std::make_unique<RecordMode>(trajectory, arm, background);

	state.RegisterMode(AppState::Mode::Idle, std::move(idleMode));
	state.RegisterMode(AppState::Mode::Run, std::move(runMode));
	state.RegisterMode(AppState::Mode::Record, std::move(recordMode));

	while (!WindowShouldClose() && !IsKeyPressed(KEY_ESCAPE))
	{
		BeginDrawing();
		ClearBackground(LIGHTGRAY);

		state.Update();

		EndDrawing();
	}
	/* clean up */
	CloseWindow();
}
