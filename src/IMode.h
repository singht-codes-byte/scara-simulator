#pragma once

#include "AppState.h"

class IMode
{
public:
    virtual ~IMode() = default;
    virtual void OnEnter() = 0;
    virtual void Update(AppState *state) = 0;
    virtual void OnExit() = 0;
};
