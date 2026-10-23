#pragma once

#include "Trajectory.h"
#include "ScaraArm.h"
#include "KinematicsCalculator.h"

class RunMode
{
public:
    void Reset();
    void Update(Trajectory &tracjectory, ScaraArm &arm);

private:
    int m_curIndex{0};
    KinematicsCalculator::JointAngles m_curAnimAngle{0.f, 0.f, 0.f};
};
