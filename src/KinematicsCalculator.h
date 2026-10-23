#pragma once
#include "raylib.h"

class KinematicsCalculator
{
public:
	struct JointAngles
	{
		float theta1;
		float theta2;
		float theta3;
		bool operator==(const JointAngles &other)
		{
			return theta1 == other.theta1 && theta2 == other.theta2 && theta3 == other.theta3;
		}
	};

	static float MoveTowards(float n1, float n2);

	static Vector2 ForwardKinematics(float theta, float l);

	static Vector2 ForwardKinematics(float theta1, float theta2, float theta3,
									 float l1, float l2, float l3);

	static JointAngles InverseKinematics(float x, float y, float l1, float l2, float l3,
										 bool elbowUp = true,
										 float toolAngleDeg = 0.0f);

	static bool IsReachable(float x, float y, float l1, float l2, float l3);
};
