#include "AppState.h"
#include "IMode.h"

AppState::~AppState() = default;

void AppState::RegisterMode(Mode mode, std::unique_ptr<IMode> handler)
{
	m_modeMap[mode] = std::move(handler);
}

void AppState::SetMode(Mode mode)
{
	if (m_modeMap.find(mode) != m_modeMap.end())
	{
		m_modeMap[m_mode]->OnExit();
		m_mode = mode;
		m_modeMap[m_mode]->OnEnter();
	}
}

AppState::Mode AppState::GetMode() const
{
	return m_mode;
}

void AppState::Update()
{
	if (m_modeMap.find(m_mode) != m_modeMap.end())
	{
		m_modeMap[m_mode]->Update(this);
	}
}

bool AppState::IsRecording() const
{
	return m_mode == Mode::Record;
}

bool AppState::IsRunning() const
{
	return m_mode == Mode::Run;
}
