#include "TrajectorySerializer.h"

#include <cstdint>
#include <fstream>
#include <limits>
#include <utility>

namespace {
constexpr std::uint32_t kFileVersion = 1;
constexpr std::uint64_t kHeaderSize = 2 * sizeof(std::uint32_t);
constexpr std::uint64_t kPoseSize = 3 * sizeof(float);
}

bool TrajectorySerializer::SaveBinary(const std::string& path, const Trajectory& trajectory) const
{
	if (trajectory.Count() > std::numeric_limits<std::uint32_t>::max())
		return false;

	std::ofstream file(path, std::ios::binary | std::ios::trunc);
	if (!file)
		return false;

	const std::uint32_t count = static_cast<std::uint32_t>(trajectory.Count());
	file.write(reinterpret_cast<const char*>(&kFileVersion), sizeof(kFileVersion));
	file.write(reinterpret_cast<const char*>(&count), sizeof(count));

	for (const KinematicsCalculator::JointAngles& pose : trajectory.Data())
	{
		file.write(reinterpret_cast<const char*>(&pose.theta1), sizeof(pose.theta1));
		file.write(reinterpret_cast<const char*>(&pose.theta2), sizeof(pose.theta2));
		file.write(reinterpret_cast<const char*>(&pose.theta3), sizeof(pose.theta3));
	}

	file.flush();
	return file.good();
}

bool TrajectorySerializer::LoadBinary(const std::string& path, Trajectory& trajectory) const
{
	std::ifstream file(path, std::ios::binary);
	if (!file)
		return false;

	std::uint32_t version = 0;
	std::uint32_t count = 0;
	file.read(reinterpret_cast<char*>(&version), sizeof(version));
	file.read(reinterpret_cast<char*>(&count), sizeof(count));
	if (!file || version != kFileVersion)
		return false;

	const std::uint64_t expectedSize = kHeaderSize +
		static_cast<std::uint64_t>(count) * kPoseSize;
	file.seekg(0, std::ios::end);
	const std::streamoff actualSize = file.tellg();
	if (actualSize < 0 || static_cast<std::uint64_t>(actualSize) != expectedSize)
		return false;
	file.seekg(static_cast<std::streamoff>(kHeaderSize), std::ios::beg);
	if (!file)
		return false;

	Trajectory loadedTrajectory;
	for (std::uint32_t index = 0; index < count; ++index)
	{
		KinematicsCalculator::JointAngles pose{};
		file.read(reinterpret_cast<char*>(&pose.theta1), sizeof(pose.theta1));
		file.read(reinterpret_cast<char*>(&pose.theta2), sizeof(pose.theta2));
		file.read(reinterpret_cast<char*>(&pose.theta3), sizeof(pose.theta3));
		if (!file)
			return false;

		loadedTrajectory.AddPose(pose.theta1, pose.theta2, pose.theta3);
	}

	trajectory = std::move(loadedTrajectory);
	return true;
}
