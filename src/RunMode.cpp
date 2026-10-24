#include "RunMode.h"

RunMode::RunMode(Trajectory &tracjectory, ScaraArm &arm, WorkArea &area)
    : tracjectory(tracjectory), arm(arm), area(area)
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
    const auto &motionArr = tracjectory.Data();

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
