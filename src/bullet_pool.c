#include "bullet_pool.h"
#include <stdlib.h>

void InitBulletPool(BulletPool* const pool, const unsigned int size, const Vector2 startPos,
    Texture2D* sprite, const unsigned int collisionSide, const bool drawCollision)
{
    TraceLog(LOG_INFO, "Initializing bullet pool...");
    pool->size = size;

    pool->bullets = (Bullet*)malloc(size * sizeof(Bullet));
    if(pool->bullets == NULL)
    {
        TraceLog(LOG_FATAL, "Could not initialize bullet pool");
        exit(-2);
    }

    TraceLog(LOG_INFO, "Using bullet Sprite: %u", sprite->id);

    for(int i = 0; i < size; ++i)
    {
        InitBullet(&(pool->bullets[i]), startPos, sprite, collisionSide, drawCollision);
    }

    TraceLog(LOG_INFO, "Bullet Pool Initialized!");
}

void FreeBulletPool(BulletPool* pool)
{
    free(pool->bullets);
    pool->size = 0;

    TraceLog(LOG_INFO, "Bullet Pool successfully deallocated!");
}

Bullet* GetBulletFromPool(BulletPool* const pool)
{
    for(int i = 0; i < pool->size; ++i)
    {
        Bullet* b = &(pool->bullets[i]);
        if(!b->active) return b;
        else continue;
    }

    return NULL;
}

void UpdatePooledBullets(BulletPool* const pool, float deltaTime)
{
    for(int i = 0; i < pool->size; ++i)
    {
        if(!pool->bullets[i].active) continue; // save some trouble for the stack by not calling function
        UpdateBullet(&(pool->bullets[i]), deltaTime);
    }
}

void DrawPooledBullets(const BulletPool* const pool)
{
    for(int i = 0; i < pool->size; ++i)
    {
        if(!pool->bullets[i].active) continue;
        DrawBullet(&(pool->bullets[i]));
    }
}
