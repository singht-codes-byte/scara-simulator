#include "WorkArea.h"

void WorkArea::Draw(float radius)
{
    Vector2 origin{(float)GetScreenWidth() / 2, (float)GetScreenHeight() / 2};

    DrawCircle(origin.x, origin.y, (int)(radius), BEIGE);

    const int kGridRows = 2;
    const int kGridCols = 8;
    const float kCellWidth = 60;
    const float kCellHeight = 120;

    const float kTotalWidth = kCellWidth * kGridCols;
    /*draw frame*/
    for (int u = 0; u < kGridCols; u++)
    {
        for (int v = 0; v < kGridRows; v++)
        {
            Vector2 cellPos{origin.x - kTotalWidth / 2.f, origin.y - 300};

            cellPos.x += u * kCellWidth;
            cellPos.y += v * kCellHeight;

            if (IsMarkedComplete({cellPos.x, cellPos.y, kCellWidth, kCellHeight}))
            {
                DrawRectangle(cellPos.x, cellPos.y, kCellWidth, kCellHeight, LIME);
                DrawRectangleLines(cellPos.x, cellPos.y, kCellWidth, kCellHeight, DARKGREEN);
            }
            else
            {
                DrawRectangleLines(cellPos.x, cellPos.y, kCellWidth, kCellHeight, DARKGREEN);
            }
        }
    }

    /*draw source*/
    DrawRectangleLines(origin.x - kCellWidth / 2.f, origin.y + 160, kCellWidth, kCellHeight, DARKGREEN);
}

void WorkArea::MarkComplete(Vector2 coord)
{
    m_completedCoord.push_back(coord);
}

void WorkArea::Reset()
{
    m_completedCoord.clear();
}

bool WorkArea::IsMarkedComplete(Rectangle rect)
{
    for (auto &item : m_completedCoord)
    {
        if (CheckCollisionPointRec(item, rect))
            return true;
    }
    return false;
}
