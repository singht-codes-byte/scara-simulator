#include "KinematicsCalculator.h"

#include <algorithm>
#include <cmath>

namespace
{
	constexpr float kReachabilityEpsilon = 1.0e-5f;

	float DegreesToRadians(float degrees)
	{
		return degrees * PI / 180.0f;
	}

	float RadiansToDegrees(float radians)
	{
		return radians * 180.0f / PI;
	}

	float NormalizeDegrees(float degrees)
	{
		degrees = std::fmod(degrees, 360.0f);
		if (degrees > 180.0f)
			degrees -= 360.0f;
		else if (degrees <= -180.0f)
			degrees += 360.0f;
		return degrees;
	}

	bool IsFiniteNonnegative(float value)
	{
		return std::isfinite(value) && value >= 0.0f;
	}

	bool IsWithinReach(float distance, float firstLength, float secondLength)
	{
		const float maximumReach = firstLength + secondLength;
		const float minimumReach = std::fabs(firstLength - secondLength);
		const float tolerance = kReachabilityEpsilon/* * std::max(1.0f, maximumReach)*/;
		return distance >= minimumReach - tolerance &&
			   distance <= maximumReach + tolerance;
	}
}

float KinematicsCalculator::MoveTowards(float n1, float n2)
{
	const float kStepSize = 1.f;

	if (n1 != n2)
	{
		n1 = (n1 < n2) ? n1 + kStepSize : n1 - kStepSize;
	}

	return n1;
}

Vector2 KinematicsCalculator::ForwardKinematics(
	float theta, float l)
{
	const float angle = DegreesToRadians(theta);

	return {l * std::cos(angle), l * std::sin(angle)};
}

Vector2 KinematicsCalculator::ForwardKinematics(
	float theta1, float theta2, float theta3, float l1, float l2, float l3)
{
	const float angle1 = DegreesToRadians(theta1);
	const float angle2 = DegreesToRadians(theta1 + theta2);
	const float angle3 = DegreesToRadians(theta1 + theta2 + theta3);

	return {
		l1 * std::cos(angle1) + l2 * std::cos(angle2) + l3 * std::cos(angle3),
		l1 * std::sin(angle1) + l2 * std::sin(angle2) + l3 * std::sin(angle3)};
}

KinematicsCalculator::JointAngles KinematicsCalculator::InverseKinematics(
	float x, float y, float l1, float l2, float l3, bool elbowUp, float toolAngleDeg)
{
	const JointAngles invalidSolution{0.0f, 0.0f, 0.0f};

	float requestedToolAngle = DegreesToRadians(toolAngleDeg);

	float toolAngle = requestedToolAngle;
	float wristX = x - l3 * std::cos(toolAngle);
	float wristY = y - l3 * std::sin(toolAngle);
	float wristDistance = std::hypot(wristX, wristY);

	if (!IsWithinReach(wristDistance, l1, l2))
	{
		// Search for a reachable tool orientation.
		bool found = false;

		for (int angle = 0; angle < 360; ++angle)
		{
			toolAngle = DegreesToRadians(static_cast<float>(angle));

			wristX = x - l3 * std::cos(toolAngle);
			wristY = y - l3 * std::sin(toolAngle);
			wristDistance = std::hypot(wristX, wristY);

			if (IsWithinReach(wristDistance, l1, l2))
			{
				found = true;
				break;
			}
		}

		if (!found)
			return invalidSolution;
	}

	float theta1 = 0.0f;
	float theta2 = 0.0f;
	if (l1 == 0.0f || l2 == 0.0f)
	{
		if (l1 == 0.0f && l2 == 0.0f)
		{
			if (wristDistance > kReachabilityEpsilon)
				return invalidSolution;
		}
		else
		{
			theta1 = std::atan2(wristY, wristX);
		}
	}
	else
	{
		const float cosineTheta2 = std::clamp(
			(wristDistance * wristDistance - l1 * l1 - l2 * l2) /
				(2.0f * l1 * l2),
			-1.0f, 1.0f);
		const float sineMagnitude = std::sqrt(
			std::max(0.0f, 1.0f - cosineTheta2 * cosineTheta2));
		const float sineTheta2 = elbowUp ? sineMagnitude : -sineMagnitude;
		theta2 = std::atan2(sineTheta2, cosineTheta2);
		theta1 = std::atan2(wristY, wristX) -
				 std::atan2(l2 * sineTheta2, l1 + l2 * cosineTheta2);
	}

	return {
		NormalizeDegrees(RadiansToDegrees(theta1)),
		NormalizeDegrees(RadiansToDegrees(theta2)),
		NormalizeDegrees(toolAngleDeg - RadiansToDegrees(theta1 + theta2))};
}

bool KinematicsCalculator::IsReachable(float x, float y, float l1, float l2, float l3)
{
	if (!std::isfinite(x) || !std::isfinite(y) ||
		!IsFiniteNonnegative(l1) || !IsFiniteNonnegative(l2) ||
		!IsFiniteNonnegative(l3))
	{
		return false;
	}

	const float maximumReach = l1 + l2 + l3;
	const float longestLink = std::max({l1, l2, l3});
	const float minimumReach = std::max(0.0f, longestLink - (maximumReach - longestLink));
	const float distance = std::hypot(x, y);
	const float tolerance = kReachabilityEpsilon * std::max(1.0f, maximumReach);

	return distance >= minimumReach - tolerance &&
		   distance <= maximumReach + tolerance;
}
