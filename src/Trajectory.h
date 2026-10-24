#pragma once

#include <cstddef>
#include <vector>

#include "KinematicsCalculator.h"

class Trajectory {
public:
	void AddPose(float theta1, float theta2, float theta3);
	void ModifyPose(int index, float theta1, float theta2, float theta3);
	void Clear();
	std::size_t Count() const;
	const std::vector<KinematicsCalculator::JointAngles>& Data() const;

private:
	std::vector<KinematicsCalculator::JointAngles> m_poses;
};
