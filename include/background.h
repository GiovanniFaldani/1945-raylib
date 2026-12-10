#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "raylib.h"
#include "sprites.h"

#define ISLAND_SPRITE_SIDE 64
#define SEA_SPRITE_SIDE 31

typedef struct Background
{
    Texture2D sea;
    float seaScrollOffset;
    float seaScrollSpeed;

    Texture2D islands[3];
    Vector2 islandPos;
    int activeIslandId;

    float islandSpawnInterval;
    float islandSpawnCooldown;
    float islandScrollSpeed;
    float islandLifetime;

} Background;

void InitBackground(Background* const background, const Image* const atlas, const float seaScrollSpeed,
    const float islandScrollSpeed);

void UpdateBackground(Background* const background, float deltaTime);

void DrawBackground(const Background* const background);

void FreeBackground(Background* background);

#endif // BACKGROUND_H