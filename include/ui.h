
#ifndef UI_H
#define UI_H

#include "raylib.h"
#include "player.h"

#define UI_HEIGHT 100
#define LIVES_SPRITE_SIDE 32
#define LIFEBAR_UNIT_WIDTH 64

extern int gameOver;

typedef struct UI
{
    Texture2D livesSprite;
    SpriteAnimation gameOver;
} UI;

void InitUI(UI* const ui, const Image* const atlas);

void FreeUI(UI* ui);

void DrawUI(UI* const ui, const Player* const player);

#endif // UI_H