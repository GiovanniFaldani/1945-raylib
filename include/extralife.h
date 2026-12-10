#ifndef EXTRALIFE_H
#define EXTRALIFE_H

#include "raylib.h"

#define EXTRALIFE_SPRITE_SIDE 32
#define EXTRALIFE_SPAWN_CHANCE 5

#pragma region extralife

typedef struct ExtraLife
{
    float speed;
    Vector2 startPos;
    Vector2 currPos;

    // Sprite
    Texture2D* sprite;

    // Collision
    unsigned int collisionSide;
    Rectangle collision;
    bool drawCollision;

    // Pooling
    bool active;
    float lifeTime;
} ExtraLife;


void InitExtraLife(ExtraLife* const extraLife, const Vector2 startPos, 
    Texture2D* const sprite, const unsigned int collisionSide, const bool drawCollision);

void SpawnExtraLife(ExtraLife* const extraLife, const Vector2 origin,
    const float speed, const float lifeTime);

void UpdateExtraLife(ExtraLife* const extraLife, float deltaTime);

void DrawExtraLife(const ExtraLife* const extraLife);

void DeactivateExtraLife(ExtraLife* const extraLife);

#pragma endregion // extralife

#pragma region extralifePool

typedef struct ExtraLifePool
{
    Texture2D sprite;
    ExtraLife* extraLives;
    unsigned int size;
} ExtraLifePool;

void InitExtraLifePool(ExtraLifePool* const pool, const unsigned int size, const Image* const atlas,
    const unsigned int collisionSide, const bool drawCollision);

void FreeExtraLifePool(ExtraLifePool* pool);

ExtraLife* GetExtraLifeFromPool(ExtraLifePool* const pool);

void UpdatePooledExtraLives(ExtraLifePool* const pool, float deltaTime);

void DrawPooledExtraLives(const ExtraLifePool* const pool);


#pragma endregion // extralifePool


#endif // EXTRALIFE_H