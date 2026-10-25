#pragma once

#include "IMode.h"
#include "Trajectory.h"
#include "ScaraArm.h"
#include "KinematicsCalculator.h"
#include "WorkArea.h"
#include "RayButton.h"
#include <memory>

class RunMode : public IMode
{
public:
    RunMode(Trajectory &tracjectory,
            ScaraArm &arm,
            WorkArea &area);
    void OnEnter() override;
    void Update(AppState *state) override;
    void OnExit() override;

protected:
    void RunAnimation();
    void UpdateInfo();

private:
    int m_curIndex{0};
    KinematicsCalculator::JointAngles m_curAnimAngle{0.f, 0.f, 0.f};
    Trajectory &trajectory;
    ScaraArm &arm;
    WorkArea &area;
    std::unique_ptr<Button> backButton;
};
