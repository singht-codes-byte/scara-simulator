#pragma once

#include <string>

#include "Trajectory.h"

class TrajectorySerializer {
public:
	bool SaveBinary(const std::string& path, const Trajectory& trajectory) const;
	bool LoadBinary(const std::string& path, Trajectory& trajectory) const;
};
