#pragma once
#include <map>
#include <memory>

class IMode;
class AppState
{
public:
	enum class Mode
	{
		Idle,
		Record,
		Run
	};

	~AppState();

	void RegisterMode(Mode mode, std::unique_ptr<IMode> handler);
	void SetMode(Mode mode);
	Mode GetMode() const;
	void Update();

	bool IsRecording() const;
	bool IsRunning() const;

private:
	Mode m_mode{Mode::Idle};
	std::map<Mode, std::unique_ptr<IMode>> m_modeMap;
};
