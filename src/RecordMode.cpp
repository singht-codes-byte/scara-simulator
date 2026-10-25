#include "RecordMode.h"
#include "TrajectorySerializer.h"
#include <sstream>

RecordMode::RecordMode(Trajectory& tracjectory, ScaraArm& arm, WorkArea& area)
    : trajectory(tracjectory), arm(arm), area(area)
{
    float buttonStart = 20;
    backButton = std::make_unique<Button>(
        "Back", Rectangle{ (float)GetScreenWidth() - 160, buttonStart, 140, 40 }, BROWN);
    saveButton = std::make_unique<Button>(
        "Save", Rectangle{ (float)GetScreenWidth() - 160, buttonStart + 50, 140, 40 }, BLUE);
    clearButton = std::make_unique<Button>(
        "Clear", Rectangle{ (float)GetScreenWidth() - 160, buttonStart + 100, 140, 40 }, BLUE);
    nextButton = std::make_unique<Button>(
        "Next", Rectangle{ (float)GetScreenWidth() - 160, buttonStart + 150, 140, 40 }, BLUE);
    prevButton = std::make_unique<Button>(
        "Prev", Rectangle{ (float)GetScreenWidth() - 160, buttonStart + 200, 140, 40 }, BLUE);
    updateButton = std::make_unique<Button>(
        "Update Pos", Rectangle{ (float)GetScreenWidth() - 160, buttonStart + 250, 140, 40 }, BLUE);
}

void RecordMode::OnEnter()
{
    m_curIndex = 0;
    m_curAnimAngle.theta1 = 0.f;
    m_curAnimAngle.theta2 = 0.f;
    m_curAnimAngle.theta3 = 0.f;
    if (trajectory.Data().size() > 0)
    {
        m_curAnimAngle = trajectory.Data().at(m_curIndex);
    }
    area.Reset();
}

void RecordMode::Update(AppState *state)
{
    float radius(arm.GetTotalLength() + 20);
    Vector2 center { (float)GetScreenWidth() / 2, (float)GetScreenHeight() / 2 };

    area.Draw(radius);

    UpdateArm();

    UpdateInfo();

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        const Vector2 mouse = GetMousePosition();
        if (backButton->isClicked(mouse))
        {
            state->SetMode(AppState::Mode::Idle);
        }
        else if (saveButton->isClicked(mouse))
        {
            OnSaveButton();
        }
        else if (nextButton->isClicked(mouse))
        {
            OnNextButton();
        }
        else if (prevButton->isClicked(mouse))
        {
            OnPrevButton();
        }
        else if (clearButton->isClicked(mouse))
        {
            OnClearButton();
        }
        else if (updateButton->isClicked(mouse))
        {
            OnUpdateButton();
        }
        else if (CheckCollisionPointCircle(mouse, center, radius))
        {
            OnAreaMouseClicked(mouse);
        }
    }
    backButton->draw();
    saveButton->draw();
    clearButton->draw();
    nextButton->draw();
    prevButton->draw();
    updateButton->draw();
}

void RecordMode::OnExit()
{
}

void RecordMode::OnSaveButton()
{
    TrajectorySerializer serializer;
    serializer.SaveBinary("scaramotion.bin", trajectory);
}

void RecordMode::OnNextButton()
{
    if (m_curIndex < trajectory.Data().size())
    {
        ++m_curIndex; // can move past the end
    }
    if (m_curIndex < trajectory.Data().size())
    {
        m_curAnimAngle = trajectory.Data().at(m_curIndex);
    }
}

void RecordMode::OnPrevButton()
{
    if (m_curIndex > 0)
    {
        --m_curIndex;
        m_curAnimAngle = trajectory.Data().at(m_curIndex);
    }
}

void RecordMode::OnUpdateButton()
{
    if (m_curIndex == trajectory.Data().size())
    {
        trajectory.AddPose(m_curAnimAngle.theta1, m_curAnimAngle.theta2, m_curAnimAngle.theta3);
        ++m_curIndex;
    }
    else if (m_curIndex < trajectory.Data().size())
    {
        trajectory.ModifyPose(m_curIndex, m_curAnimAngle.theta1, m_curAnimAngle.theta2, m_curAnimAngle.theta3);
    }
}

void RecordMode::OnClearButton()
{
    trajectory.Clear();
    m_curIndex = 0;
    m_curAnimAngle.theta1 = 0.f;
    m_curAnimAngle.theta2 = 0.f;
    m_curAnimAngle.theta3 = 0.f;
}

void RecordMode::OnAreaMouseClicked(Vector2 coord)
{
    coord.x = coord.x - GetScreenWidth() / 2;
    coord.y = GetScreenHeight() / 2 - coord.y;
    m_curAnimAngle = KinematicsCalculator::InverseKinematics(coord.x, coord.y, arm.L1(), arm.L2(), arm.L3(), true);
    // round the numbers, stick to pixels
    m_curAnimAngle = { std::roundf(m_curAnimAngle.theta1), std::roundf(m_curAnimAngle.theta2), std::roundf(m_curAnimAngle.theta3) };
}

void RecordMode::UpdateInfo()
{
    const int kFontSize = 20;

    DrawText("RECORD MODE", 20, 40, kFontSize + 10, BLACK);
    DrawText("Rotate Joint1 Q/W", 20, 80, kFontSize, BLACK);
    DrawText("Rotate Joint2 A/S", 20, 110, kFontSize, BLACK);
    DrawText("Rotate Joint3 Z/X", 20, 140, kFontSize, BLACK);

    std::stringstream indexInfo;
    indexInfo << "Steps (Cur/Total) : " << m_curIndex << " / " << (int)trajectory.Data().size();
    DrawText(indexInfo.str().c_str(), 20, GetScreenHeight() - 100, kFontSize, BLACK);

    std::stringstream angleInfo;
    angleInfo << "Angles Degree J1 = " << m_curAnimAngle.theta1 << " J2 = " << m_curAnimAngle.theta2 << " J3 = " << m_curAnimAngle.theta3;
    DrawText(angleInfo.str().c_str(), 20, GetScreenHeight() - 50, kFontSize, BLACK);
}

void RecordMode::UpdateArm()
{
    if (IsKeyDown(KEY_Q))
    {
        IncrementAngle(m_curAnimAngle.theta1);
    }
    else if (IsKeyDown(KEY_W))
    {
        DecrementAngle(m_curAnimAngle.theta1);
    }
    else if (IsKeyDown(KEY_A))
    {
        IncrementAngle(m_curAnimAngle.theta2);
    }
    else if (IsKeyDown(KEY_S))
    {
        DecrementAngle(m_curAnimAngle.theta2);
    }
    else if (IsKeyDown(KEY_Z))
    {
        IncrementAngle(m_curAnimAngle.theta3);
    }
    else if (IsKeyDown(KEY_X))
    {
        DecrementAngle(m_curAnimAngle.theta3);
    }

    arm.SetJointAngles(m_curAnimAngle.theta1, m_curAnimAngle.theta2, m_curAnimAngle.theta3);

    // update joints position
    arm.UpdatePoseFromJoints();

    arm.Draw();
}

void RecordMode::IncrementAngle(float& angle)
{
    angle += 1.0f;
    if (angle >= 360)
        angle = 0;
}

void RecordMode::DecrementAngle(float& angle)
{
    angle -= 1.0f;
    if (angle <= -360)
        angle = 0;
}
