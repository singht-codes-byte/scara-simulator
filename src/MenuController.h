#pragma once

class MenuController {
public:
	void Draw();
	void HandleInput();
	void OnSwitchToRecord();
	void OnSwitchToRun();
	void OnLoadTrajectory();
	void OnSaveTrajectory();
};
