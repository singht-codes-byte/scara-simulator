#include "IdleMode.h"
#include "raylib.h"

IdleMode::IdleMode()
{
    recordButton = std::make_unique<Button>("Record", Rectangle{20, 120, 140, 40}, BEIGE);
    runButton = std::make_unique<Button>("Run", Rectangle{180, 120, 140, 40}, BEIGE);
}

void IdleMode::OnEnter()
{
}

void IdleMode::Update(AppState *state)
{
    const int kFontSize = 30;

    DrawText("SCARA Simulator", 20, 80, kFontSize, BLACK);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        const Vector2 mouse = GetMousePosition();
        if (recordButton->isClicked(mouse))
        {
            state->SetMode(AppState::Mode::Record);
        }
        else if (runButton->isClicked(mouse))
        {
            state->SetMode(AppState::Mode::Run);
        }
    }
    recordButton->draw();
    runButton->draw();
}

void IdleMode::OnExit()
{
}
