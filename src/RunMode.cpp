#include "RunMode.h"
#include "TrajectorySerializer.h"
#include <sstream>

RunMode::RunMode(Trajectory &tracjectory, ScaraArm &arm, WorkArea &area)
    : trajectory(tracjectory), arm(arm), area(area)
{
    backButton = std::make_unique<Button>(
        "Back", Rectangle{(float)GetScreenWidth() - 160, 20, 140, 40}, BROWN);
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

    // if data not availale load demo data
    const float testPoses[][3] =
        {
            {-131, 90, 41},
            {-250, 41, 32},
            {-250, 103, -33},
            {-271, 68, 23},
            {-266, 126, -41},
            {-290, 87, 23},
            {-287, 141, -35},
            {-303, 86, 37},
            {-312, 148, -17},
            {-316, 83, 53},
            {-336, 133, 25},
            {-253, -84, -24},
            {-257, -138, 34},
            {-270, -69, -20},
            {-274, -127, 41},
            {-284, -57, -20},
            {-292, -105, 36}};

    trajectory.Clear();
    for (const auto &pose : testPoses)
    {
        trajectory.AddPose(pose[0], pose[1], pose[2]);
    }
}

void RunMode::Update(AppState *state)
{
    area.Draw(arm.GetTotalLength() + 20);

    RunAnimation();

    arm.Draw();

    UpdateInfo();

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

void RunMode::UpdateInfo()
{
    const int kFontSize = 20;

    DrawText("RUN MODE", 20, 40, kFontSize + 10, BLACK);

    std::stringstream indexInfo;
    indexInfo << "Steps (Cur/Total) : " << m_curIndex << " / " << (int)trajectory.Data().size();
    DrawText(indexInfo.str().c_str(), 20, GetScreenHeight() - 100, kFontSize, BLACK);

    std::stringstream angleInfo;
    angleInfo << "Angles Degree J1 = " << m_curAnimAngle.theta1 << " J2 = " << m_curAnimAngle.theta2 << " J3 = " << m_curAnimAngle.theta3;
    DrawText(angleInfo.str().c_str(), 20, GetScreenHeight() - 50, kFontSize, BLACK);
}

void RunMode::OnExit()
{
}
