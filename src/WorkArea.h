#pragma once

#include "raylib.h"
#include <vector>
class WorkArea
{
public:
    void Draw(Vector2 origin, float radius);
    void MarkComplete(Vector2 coord);
    void Reset();
protected:
    bool IsMarkedComplete(Rectangle rect);
private:
    std::vector<Vector2> m_completedCoord;
};
