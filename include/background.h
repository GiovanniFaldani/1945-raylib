#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "raylib.h"
#include "sprites.h"

typedef struct Background
{
    Texture2D island1;
    Texture2D island2;
    Texture2D island3;
} Background;

void InitBackground(Background* const background, const Image* const atlas);

void DrawBackground();

void FreeBackground();

#endif // BACKGROUND_H