#pragma once
#include <debug-heplers/external-linkage/debug_rendering.h>

void customDrawVector2D(const float xStart, const float yStart, const float xEnd, const float yEnd)
{
    DrawLine(xStart, yStart, xEnd, yEnd, RED);
}

void customDrawPoint2D(const float xPoint, const float yPoint, const float size)
{
    DrawCircle(xPoint, yPoint, size, BLUE);

}


void registerMethods()
{
    imperfecta_registerDrawVector2DMethod(customDrawVector2D);
    imperfecta_registerDrawPoint2DMethod(customDrawPoint2D);
}


