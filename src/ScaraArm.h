#pragma once

#include "raylib.h"

class ScaraArm {
public:
	ScaraArm(float l1, float l2, float l3, Vector2 origin);

	void SetJointAngles(float theta1, float theta2, float theta3);
	void SetJointAngle(int index, float value);
	void UpdatePoseFromJoints();

    float GetTotalLength() const;
    
	void Draw() const;

	// link lengths
	float L1() const;
	float L2() const;
	float L3() const;

private:
	float m_l1;
	float m_l2;
	float m_l3;
	float m_theta1;
	float m_theta2;
	float m_theta3;
	Vector2 m_origin;

	Vector2 m_joint1;
	Vector2 m_joint2;
	Vector2 m_joint3;
	Vector2 m_endEffectorL;
	Vector2 m_endEffectorR;
};
