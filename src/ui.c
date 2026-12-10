#include "ui.h"

void InitUI(UI* const ui, const Image* const atlas)
{
    ui->livesSprite = SelectSprite(atlas, (Rectangle){136, 202, LIVES_SPRITE_SIDE, LIVES_SPRITE_SIDE}); 
    ui->gameOver = CreateSpriteAnimation(atlas, 6, (Rectangle[]){
        (Rectangle){302, 502, 99, 15},
        (Rectangle){302, 519, 99, 15}
    }, 2);
}

void FreeUI(UI* ui)
{
    UnloadTexture(ui->livesSprite);
    DisposeSpriteAnimation(&(ui->gameOver));
}

void DrawUI(UI* const ui, const Player* const player)
{
    // draw UI background
    DrawRectangle(0, GetScreenHeight() - UI_HEIGHT, GetScreenWidth(), UI_HEIGHT, GRAY);

    if(!gameOver)
    {
        // Draw player lives
        for(int i = 0; i < player->lives; ++i)
        {
            Rectangle dest = (Rectangle)
            {
                15 + i * LIVES_SPRITE_SIDE, GetScreenHeight() - UI_HEIGHT + 15,
                LIVES_SPRITE_SIDE, LIVES_SPRITE_SIDE
            };
            Vector2 origin = (Vector2){0, 0};
            DrawStaticSprite(&(ui->livesSprite), dest, origin, 0, WHITE);
        }

        // Draw player energy
        DrawRectangle(15, GetScreenHeight() - UI_HEIGHT + 55, 3 * LIFEBAR_UNIT_WIDTH, 32, RED);
        for(int i = 0; i < player->HP; ++i)
        {
            DrawRectangle(15 + (i * LIFEBAR_UNIT_WIDTH), GetScreenHeight() - UI_HEIGHT + 55, 
                LIFEBAR_UNIT_WIDTH, 32, GREEN);
        }

    }
    else
    {
        Rectangle dest = (Rectangle)
        {
            15, GetScreenHeight() - UI_HEIGHT + 30,
            99, 15
        };
        Vector2 origin = (Vector2){0, 0};

        // Draw game over instead of player lives and energy
        DrawSpriteAnimationPro(&(ui->gameOver), dest, origin, 0, WHITE);
    }

    // Draw score
    DrawText(TextFormat("Score: %08i", player->score), GetScreenWidth() * 0.5 - 50,
        GetScreenHeight() - UI_HEIGHT + 30, 20, YELLOW);
}