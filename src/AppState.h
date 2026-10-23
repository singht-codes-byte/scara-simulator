#pragma once

class AppState {
public:
	enum class Mode { Idle, Record, Run };

	void SetMode(Mode mode);
	Mode GetMode() const;
	bool IsRecording() const;
	bool IsRunning() const;
private:
    Mode m_mode{Mode::Idle};
};
