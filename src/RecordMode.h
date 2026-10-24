#pragma once
#include "Trajectory.h"
#include "ScaraArm.h"
#include "KinematicsCalculator.h"
#include "WorkArea.h"
#include "IMode.h"
#include "RayButton.h"
#include <map>

class RecordMode : public IMode
{
public:
    RecordMode(Trajectory& tracjectory,
        ScaraArm& arm,
        WorkArea& area);

    void OnEnter() override;
    void Update(AppState *state) override;
    void OnExit() override;

protected:
    void OnSaveButton();
    void OnNextButton();
    void OnPrevButton();
    void OnUpdateButton();
    void OnClearButton();
    void OnAreaMouseClicked(Vector2 coord);

    void UpdateInfo();
    void UpdateArm();

    void IncrementAngle(float& angle);
    void DecrementAngle(float& angle);

private:
    std::unique_ptr<Button> backButton;
    std::unique_ptr<Button> saveButton;
    std::unique_ptr<Button> clearButton;
    std::unique_ptr<Button> nextButton;
    std::unique_ptr<Button> prevButton;
    std::unique_ptr<Button> updateButton;

    Trajectory& tracjectory;
    ScaraArm& arm;
    WorkArea& area;

    int m_curIndex{ 0 };
    KinematicsCalculator::JointAngles m_curAnimAngle{ 0.f, 0.f, 0.f };
};
