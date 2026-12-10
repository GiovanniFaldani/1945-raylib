#include "background.h"
#include <math.h>
#include <stdlib.h>

void InitBackground(Background* const background, const Image* const atlas, const float seaScrollSpeed,
    const float islandScrollSpeed)
{
    background->sea = SelectSprite(atlas, (Rectangle){269, 368, SEA_SPRITE_SIDE, SEA_SPRITE_SIDE});
    SetTextureWrap(background->sea, TEXTURE_WRAP_REPEAT); // Set texture to be used as tile
    background->seaScrollOffset = 0.f;
    background->seaScrollSpeed = seaScrollSpeed;

    for(int i = 0; i < 3; ++i)
    {
        background->islands[i] = SelectSprite(atlas,
            (Rectangle){103 + i * 65, 499, ISLAND_SPRITE_SIDE, ISLAND_SPRITE_SIDE});
    }
    background->islandPos = (Vector2){10000, -10000};
    background->activeIslandId = -1;

    background->islandScrollSpeed = islandScrollSpeed;
    background->islandLifetime = 20.f;
    background->islandSpawnInterval = 5.f;
    background->islandSpawnCooldown = 5.f;
}

void FreeBackground(Background* background)
{
    UnloadTexture(background->sea);
    for (int i = 0; i < 3; ++i)
    {
        UnloadTexture(background->islands[i]);
    }
}

void UpdateBackground(Background* const background, float deltaTime)
{
    // float mod operation to avoid overflows
    background->seaScrollOffset = fmodf( 
        background->seaScrollOffset - background->seaScrollSpeed * deltaTime,
        SEA_SPRITE_SIDE
    );

    if(background->islandLifetime > 0)
    {
        background->islandLifetime -= deltaTime;
        background->islandPos.y += background->islandScrollSpeed * deltaTime;

        if(background->islandLifetime <= 0)
        {
            background->islandSpawnCooldown = background->islandSpawnInterval + rand() % 10 - 5;
        }
    }

    if(background->islandSpawnCooldown > 0)
    {
        background->islandSpawnCooldown -= deltaTime;
        if(background->islandSpawnCooldown <= 0)
        {
            // Spawn island in random position
            background->activeIslandId = rand() % 3;
            background->islandPos = (Vector2){ rand() % (479 - 1 + 1) + 1, -64 };
            background->islandLifetime = 20.f;
        }
    }
}

void DrawBackground(const Background* const background)
{
    const float scrollOffset = floorf(background->seaScrollOffset);

    // Pan rect over tiled texture and render in place
    DrawTexturePro(
        background->sea,
        (Rectangle){0, background->seaScrollOffset, 
                    GetScreenWidth(), GetScreenHeight()},
        (Rectangle){0, 0, GetScreenWidth(), GetScreenHeight()},
        (Vector2){0, 0},
        0,
        WHITE
    );

    // draw island if active
    if(background->islandLifetime > 0 && background->activeIslandId != -1)
    {
        Rectangle dest = (Rectangle){
            background->islandPos.x,
            background->islandPos.y,
            ISLAND_SPRITE_SIDE,
            ISLAND_SPRITE_SIDE
        };
        Vector2 origin = (Vector2){0,0};

        DrawStaticSprite(
            &(background->islands[background->activeIslandId]),
            dest,
            origin,
            0,
            WHITE
        );
    }
}

