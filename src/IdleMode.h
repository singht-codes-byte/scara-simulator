#pragma once
#include "IMode.h"
#include "RayButton.h"
#include <memory>

class IdleMode : public IMode
{
public:
    IdleMode();

    void OnEnter() override;
    void Update(AppState *state) override;
    void OnExit() override;

private:
    std::unique_ptr<Button> recordButton;
    std::unique_ptr<Button> runButton;
};
