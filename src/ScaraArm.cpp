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
}

Vector2 ScaraArm::GetEndWorldPos()
{
	return Vector2{
		m_origin.x + m_joint1.x + m_joint2.x + m_joint3.x,
		m_origin.y - m_joint1.y - m_joint2.y - m_joint3.y
	};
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
	DrawArm({ x, y }, { x + m_joint1.x , y - m_joint1.y }, 50.f);

	/*draw joint 2*/
	x = x + m_joint1.x;
	y = y - m_joint1.y;
	DrawArm({ x, y }, { x + m_joint2.x , y - m_joint2.y }, 50.f);

	/*draw joint 3*/
	x = x + m_joint2.x;
	y = y - m_joint2.y;
	DrawArm({ x, y }, { x + m_joint3.x , y - m_joint3.y }, 50.f);

	/*draw end effector*/
	x = x + m_joint3.x;
	y = y - m_joint3.y;
	DrawEnd({ x, y });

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

void ScaraArm::DrawArm(Vector2 start, Vector2 end, float thickness) const
{
	DrawLineEx(start, end, thickness, DARKGRAY);
	DrawCircleV(start, thickness / 2.f, DARKGRAY);
	DrawCircleV(end, thickness / 2.f, DARKGRAY);

	DrawCircleV(start, 10.f, BLACK);
	DrawCircleV(end, 10.f, BLACK);
}

void ScaraArm::DrawEnd(Vector2 start) const
{
	Vector2 endEffectorL;
	Vector2 endEffectorR;

	// end effector is 90 deg left and right side, basically making a straight line from center
	endEffectorL = KinematicsCalculator::ForwardKinematics(m_theta1 + m_theta2 + m_theta3 + 90, 50);
	endEffectorR = KinematicsCalculator::ForwardKinematics(m_theta1 + m_theta2 + m_theta3 - 90, 50);

	DrawLineEx(start, { start.x + endEffectorL.x, start.y - endEffectorL.y }, 20, MAGENTA);
	DrawLineEx(start, { start.x + endEffectorR.x, start.y - endEffectorR.y }, 20, MAGENTA);
 }
