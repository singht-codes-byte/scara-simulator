#include "WorkArea.h"

void WorkArea::Draw(Vector2 origin, float radius)
{
    DrawCircleLines(origin.x, origin.y, (int)(radius), WHITE);

    /*draw frame*/
    for(int u=0;u<8;u++)
    {
        for(int v=0;v<2;v++)
            DrawRectangleLines(origin.x-100+u*20, origin.y-150+v*50, 20, 50, GREEN);
    }

    /*draw source*/
    DrawRectangleLines(origin.x-70, origin.y+20, 20, 50, GREEN);
}
