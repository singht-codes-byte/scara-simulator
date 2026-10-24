#pragma once
#include "IMode.h"
#include "RayButton.h"
#include <memory>

class RecordMode : public IMode
{
public:
    RecordMode();

    void OnEnter() override;
    void Update(AppState *state) override;
    void OnExit() override;

private:
    std::unique_ptr<Button> backButton;
};
