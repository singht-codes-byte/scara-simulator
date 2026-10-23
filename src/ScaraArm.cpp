#include "ScaraArm.h"
#include "raylib.h"
#include <math.h>
#include "KinematicsCalculator.h"

ScaraArm::ScaraArm(float l1, float l2, float l3, Vector2 origin)
	: m_l1(l1),
	  m_l2(l2),
	  m_l3(l3),
	  m_theta1(0.0f),
	  m_theta2(0.0f),
	  m_theta3(0.0f),
	  m_origin{origin}
{
	UpdatePoseFromJoints();
}

void ScaraArm::SetJointAngles(float theta1, float theta2, float theta3)
{
	m_theta1 = theta1;
	m_theta2 = theta2;
	m_theta3 = theta3;
}

void ScaraArm::SetJointAngle(int index, float value)
{
	(void)index;
	(void)value;
}

void ScaraArm::UpdatePoseFromJoints()
{
	// relative position
	m_joint1 = KinematicsCalculator::ForwardKinematics(m_theta1, m_l1);
	m_joint2 = KinematicsCalculator::ForwardKinematics(m_theta1 + m_theta2, m_l2);
	m_joint3 = KinematicsCalculator::ForwardKinematics(m_theta1 + m_theta2 + m_theta3, m_l3);

	// end effector is 90 deg left and right side, basically making a straight line from center
	m_endEffectorL = KinematicsCalculator::ForwardKinematics(m_theta1 + m_theta2 + m_theta3 + 90, 20);
	m_endEffectorR = KinematicsCalculator::ForwardKinematics(m_theta1 + m_theta2 + m_theta3 - 90, 20);
}

float ScaraArm::GetTotalLength() const
{
	return L1() + L2() + L3();
}

void ScaraArm::Draw() const
{
	float x{0.f};
	float y{0.f};

	/*draw joint 1*/
	x = m_origin.x;
	y = m_origin.y;
	DrawLine((int)x, (int)y, (int)(x + m_joint1.x), (int)(y - m_joint1.y), WHITE);
	DrawCircle((int)x, (int)y, 3, WHITE);

	/*draw joint 2*/
	x = x + m_joint1.x;
	y = y - m_joint1.y;
	DrawLine((int)x, (int)y, (int)(x + m_joint2.x), (int)(y - m_joint2.y), WHITE);
	DrawCircle((int)x, (int)y, 3, WHITE);

	/*draw joint 3*/
	x = x + m_joint2.x;
	y = y - m_joint2.y;
	DrawLine((int)x, (int)y, (int)(x + m_joint3.x), (int)(y - m_joint3.y), WHITE);
	DrawCircle((int)x, (int)y, 3, WHITE);

	/*draw end effector*/
	x = x + m_joint3.x;
	y = y - m_joint3.y;
	DrawLine((int)x, (int)y, (int)(x + m_endEffectorL.x), (int)(y - m_endEffectorL.y), MAGENTA);
	DrawLine((int)x, (int)y, (int)(x + m_endEffectorR.x), (int)(y - m_endEffectorR.y), MAGENTA);

	DrawText(TextFormat("END EFFECTOR x = %f and y = %f", m_joint3.x + m_joint2.x + m_joint1.x, m_joint3.y + m_joint2.y + m_joint1.y), 10, 450, 10, WHITE);
	DrawText(TextFormat("THETA1 = %f THETA2 = %f THETA3 = %f", m_theta1, m_theta2, m_theta3), 10, 460, 10, WHITE);
}

float ScaraArm::L1() const
{
	return m_l1;
}

float ScaraArm::L2() const
{
	return m_l2;
}

float ScaraArm::L3() const
{
	return m_l3;
}
