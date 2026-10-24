#include "Trajectory.h"

void Trajectory::AddPose(float theta1, float theta2, float theta3)
{
	m_poses.push_back({ theta1, theta2, theta3 });
}

void Trajectory::ModifyPose(int index, float theta1, float theta2, float theta3)
{
	if (index < m_poses.size())
	{
		m_poses[index] = KinematicsCalculator::JointAngles{ theta1, theta2, theta3 };
	}
}

void Trajectory::Clear()
{
	m_poses.clear();
}

std::size_t Trajectory::Count() const
{
	return m_poses.size();
}

const std::vector<KinematicsCalculator::JointAngles>& Trajectory::Data() const
{
	return m_poses;
}
