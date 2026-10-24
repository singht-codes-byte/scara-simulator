#include "RunMode.h"
#include "TrajectorySerializer.h"

RunMode::RunMode(Trajectory &tracjectory, ScaraArm &arm, WorkArea &area)
    : trajectory(tracjectory), arm(arm), area(area)
{
    backButton = std::make_unique<Button>(
        "Back", Rectangle{(float)GetScreenWidth() - 160, 20, 140, 40});
}

void RunMode::OnEnter()
{
	m_curIndex = 0;
	m_curAnimAngle.theta1 = 0.f;
	m_curAnimAngle.theta2 = 0.f;
	m_curAnimAngle.theta3 = 0.f;
	area.Reset();

	TrajectorySerializer serializer;
	if (serializer.LoadBinary("scaramotion.bin", trajectory) && trajectory.Data().size() > 0)
	{
		return; // loaded successfully
	}

	// if data not availale load dummy data
	const float testPoses[][3] =
	{
		{184, 125, 51},
		{93, -123, 30}, // 1
		{184, 125, 51},
		{93, -65, -28}, // 2
		{184, 125, 51},
		{31, 122, 27}, // 3
		{184, 125, 51},
		{53, 63, 64}, // 4
		{184, 125, 51},
		{118, -137, 19}, // 5
		{184, 125, 51},
		{113, -74, -39}, // 6
		{184, 125, 51},
		{62, 136, -19}, // 7
		{184, 125, 51},
		{67, 74, 39}, // 8
		{184, 125, 51},
		{149, -121, -28}, // 9
		{184, 125, 51},
		{128, -64, -63}, // 10
		{184, 125, 51},
		{87, 122, -28}, // 11
		{184, 125, 51},
		{87, 65, 28}, // 12
		{184, 125, 51},
		{164, -94, -70}, // 13
		{184, 125, 51},
		{130, -21, -108}, // 14
		{184, 125, 51},
		{109, 93, -22}, // 15
		{184, 125, 51},
		{114, 27, 39}, // 16
		{184, 125, 51} };

	for (const auto& pose : testPoses)
	{
		trajectory.AddPose(pose[0], pose[1], pose[2]);
	}
}

void RunMode::Update(AppState *state)
{
    area.Draw(arm.GetTotalLength() + 20);

    RunAnimation();

    arm.Draw();

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        const Vector2 mouse = GetMousePosition();
        if (backButton->isClicked(mouse))
            state->SetMode(AppState::Mode::Idle);
    }
    backButton->draw();
}

void RunMode::RunAnimation()
{
    const auto &motionArr = trajectory.Data();

    if (m_curIndex >= motionArr.size())
        return;

    auto targetAngle = motionArr[m_curIndex];
    // update angles if not reached target
    m_curAnimAngle.theta1 = KinematicsCalculator::MoveTowards(m_curAnimAngle.theta1, targetAngle.theta1);
    m_curAnimAngle.theta2 = KinematicsCalculator::MoveTowards(m_curAnimAngle.theta2, targetAngle.theta2);
    m_curAnimAngle.theta3 = KinematicsCalculator::MoveTowards(m_curAnimAngle.theta3, targetAngle.theta3);

    arm.SetJointAngles(m_curAnimAngle.theta1, m_curAnimAngle.theta2, m_curAnimAngle.theta3);

    // update joints position
    arm.UpdatePoseFromJoints();

    // if motion complete, switch to next index
    if (m_curAnimAngle == targetAngle)
    {
        area.MarkComplete(arm.GetEndWorldPos());
        m_curIndex += 1;
    }
}

void RunMode::OnExit()
{
}
