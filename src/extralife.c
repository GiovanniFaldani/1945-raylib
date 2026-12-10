#include "extralife.h"
#include "sprites.h"
#include "raymath.h"
#include <stdlib.h>

#pragma region extralife

void InitExtraLife(ExtraLife* const extraLife, const Vector2 startPos, 
    Texture2D* const sprite, const unsigned int collisionSide, const bool drawCollision)
{
     // Load behavior vars
    extraLife->startPos = startPos;
    extraLife->currPos = startPos;
    extraLife->speed = 0.f;

    // load shared sprite
    extraLife->sprite = sprite;

    // Make collision box
    extraLife->collisionSide = collisionSide;
    extraLife->collision = (Rectangle){
        startPos.x + (0.5f * EXTRALIFE_SPRITE_SIDE) - floorf(0.5f * collisionSide), 
        startPos.y + (0.5f * EXTRALIFE_SPRITE_SIDE) - floorf(0.5f * collisionSide), 
        collisionSide, 
        collisionSide
    };
    extraLife->drawCollision = drawCollision;

    // Pooling
    extraLife->active = false;
    extraLife->lifeTime = 0.f;
}

void SpawnExtraLife(ExtraLife* const extraLife, const Vector2 origin,
    const float speed, const float lifeTime)
{
    if(extraLife->active) return;
    
    extraLife->currPos = origin;
    extraLife->speed = speed;
    extraLife->lifeTime = lifeTime;
    extraLife->active = true;
}

void UpdateExtraLife(ExtraLife* const extraLife, float deltaTime)
{
    if(!extraLife->active) return;

    extraLife->lifeTime -= deltaTime;
    extraLife->currPos.y += extraLife->speed * deltaTime;

    // update collision
    extraLife->collision.x = extraLife->currPos.x + (0.5f * EXTRALIFE_SPRITE_SIDE) - 
        floorf(0.5f * extraLife->collisionSide);
    extraLife->collision.y = extraLife->currPos.y + (0.5f * EXTRALIFE_SPRITE_SIDE) - 
        floorf(0.5f * extraLife->collisionSide);

    // lifeTime check to deactivate bonus and retun to pool
    if(extraLife->lifeTime <= 0)
    {
       DeactivateExtraLife(extraLife);
    }
}

void DrawExtraLife(const ExtraLife* const extraLife)
{
    if(!extraLife->active) return;

    Rectangle dest = { extraLife->currPos.x, extraLife->currPos.y, EXTRALIFE_SPRITE_SIDE, EXTRALIFE_SPRITE_SIDE };
    Vector2 origin = { 0, 0 };

    DrawStaticSprite(extraLife->sprite, dest, origin, 0, WHITE);
    if (extraLife->drawCollision)
        DrawRectangleLines(extraLife->collision.x, extraLife->collision.y, extraLife->collisionSide, extraLife->collisionSide, GREEN);
}

void DeactivateExtraLife(ExtraLife* const extraLife)
{
    extraLife->currPos = extraLife->startPos;
    extraLife->active = false;
}

#pragma endregion // extralife

#pragma region extralifePool

void InitExtraLifePool(ExtraLifePool* const pool, const unsigned int size, const Image* const atlas,
    const unsigned int collisionSide, const bool drawCollision)
{
    TraceLog(LOG_INFO, "Initializing extra life pool...");
    pool->size = size;

    pool->extraLives = (ExtraLife*)malloc(size * sizeof(ExtraLife));
    if(pool->extraLives == NULL)
    {
        TraceLog(LOG_FATAL, "Could not initialize extra life pool");
        exit(-3);
    }

    // load sprite
    pool->sprite = SelectSprite(atlas, (Rectangle){169, 268, EXTRALIFE_SPRITE_SIDE, EXTRALIFE_SPRITE_SIDE});

    for(int i = 0; i < size; ++i)
    {
        Vector2 startPos = (Vector2){15000, 15000};
        InitExtraLife(&(pool->extraLives[i]), startPos, &(pool->sprite), collisionSide, drawCollision);
    }

    TraceLog(LOG_INFO, "Extra life Pool Initialized!");
}

void FreeExtraLifePool(ExtraLifePool* pool)
{
    // unload sprite
    UnloadTexture(pool->sprite);
    free(pool->extraLives);
    pool->size = 0;
}

ExtraLife* GetExtraLifeFromPool(ExtraLifePool* const pool)
{
    for(int i = 0; i < pool->size; ++i)
    {
        ExtraLife* l = &(pool->extraLives[i]);
        if(!l->active) return l;
        else continue;
    }

    return NULL;
}

void UpdatePooledExtraLives(ExtraLifePool* const pool, float deltaTime)
{
    for(int i = 0; i < pool->size; ++i)
    {
        if(!pool->extraLives[i].active) continue;
        UpdateExtraLife(&(pool->extraLives[i]), deltaTime);
    }
}

void DrawPooledExtraLives(const ExtraLifePool* const pool)
{
    for(int i = 0; i < pool->size; ++i)
    {
        if(!(pool->extraLives[i].active)) continue;
        DrawExtraLife(&(pool->extraLives[i]));
    }
}

#pragma endregion // extralifePool
