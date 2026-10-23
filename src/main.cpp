#include "raylib.h"
#include "AppState.h"
#include "ScaraArm.h"
#include "Trajectory.h"
#include "WorkArea.h"
#include "RunMode.h"

int main()
{
	AppState state;

	InitWindow(640, 480, "SCARA Simulator");
	SetTargetFPS(60);

	Vector2 origin{(float)GetScreenWidth() / 2, (float)GetScreenHeight() / 2};
	ScaraArm arm(100, 50, 10, origin);
	Trajectory trajectory;
	const float testPoses[][3] =
	{
		{184, 125, 51},
		{93, -123, 30},  // 1
		{184, 125, 51},
		{93, -65, -28},  // 2
		{184, 125, 51},
		{31, 122, 27},   // 3
		{184, 125, 51},
		{53, 63, 64},    // 4
		{184, 125, 51},
		{118, -137, 19}, // 5
		{184, 125, 51},
		{113, -74, -39}, // 6
		{184, 125, 51},
		{62, 136, -19},  // 7
		{184, 125, 51},
		{67, 74, 39},    // 8
		{184, 125, 51},
		{149, -121, -28},// 9
		{184, 125, 51},
		{128, -64, -63}, // 10
		{184, 125, 51},
		{87, 122, -28},  // 11
		{184, 125, 51},
		{87, 65, 28},    // 12
		{184, 125, 51},
		{164, -94, -70}, // 13
		{184, 125, 51},
		{130, -21, -108},// 14
		{184, 125, 51},
		{109, 93, -22},  // 15
		{184, 125, 51},
		{114, 27, 39},   // 16
		{184, 125, 51}
	};

	for (const auto& pose : testPoses)
	{
		trajectory.AddPose(pose[0], pose[1], pose[2]);
	}

	WorkArea background;
	RunMode runMode;

	state.SetMode(AppState::Mode::Run);
	while (!WindowShouldClose() && !IsKeyPressed(KEY_ESCAPE))
	{
		BeginDrawing();
		ClearBackground(BLACK);

		background.Draw(origin, arm.GetTotalLength() + 20);

		if (state.IsRunning())
		{
			runMode.Update(trajectory, arm);
		}
		arm.Draw();

		EndDrawing();
	}
	/* clean up */
	CloseWindow();
}
