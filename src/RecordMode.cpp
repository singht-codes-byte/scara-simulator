#include "RecordMode.h"

RecordMode::RecordMode()
{
    backButton = std::make_unique<Button>(
        "Back", Rectangle{(float)GetScreenWidth() - 160, 20, 140, 40});
}

void RecordMode::OnEnter()
{
}

void RecordMode::Update(AppState *state)
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        const Vector2 mouse = GetMousePosition();
        if (backButton->isClicked(mouse))
            state->SetMode(AppState::Mode::Idle);
    }
    backButton->draw();
}

void RecordMode::OnExit()
{
}
