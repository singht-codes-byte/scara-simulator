#include "AppState.h"

void AppState::SetMode(Mode mode)
{
	m_mode = mode;
}

AppState::Mode AppState::GetMode() const
{
	return m_mode;
}

bool AppState::IsRecording() const
{
	return m_mode == Mode::Record;
}

bool AppState::IsRunning() const
{
	return m_mode == Mode::Run;
}
