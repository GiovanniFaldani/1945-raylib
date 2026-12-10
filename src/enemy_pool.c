#include "enemy_pool.h"
#include <stdlib.h>

void InitEnemyPool(EnemyPool* const pool, const EnemyType type,  const unsigned int size, const unsigned int startHP,
    const unsigned int damage, const float hSpeed, const float vSpeed, const float shotInterval,
    const Vector2 startPos, Texture2D* const enemySprite, SpriteAnimation* const enemyDeath,
    const unsigned int collisionSide, const bool drawCollision, Sound* const shooting, 
    Sound* const explosion, BulletPool* const bulletPool)
{
    // init the given size of enemies of given type
    TraceLog(LOG_INFO, "Initializing enemy pool...", type);
    pool->size = size;

    pool->enemies = (Enemy*)malloc(size * sizeof(Enemy));
    if(pool->enemies == NULL)
    {
        TraceLog(LOG_FATAL, "Could not initialize enemy pool", type);
        exit(-2);
    }

    for(int i = 0; i < size; ++i)
    {
        InitEnemy(&(pool->enemies[i]), type, bulletPool, startHP, damage, hSpeed, vSpeed, shotInterval,
            startPos, enemySprite, enemyDeath, collisionSide, drawCollision, shooting, explosion);
    }

    TraceLog(LOG_INFO, "Enemy Pool Initialized!");
}

void FreeEnemyPool(EnemyPool* pool)
{
    free(pool->enemies);
    pool->size = 0;

    TraceLog(LOG_INFO, "Enemy Pool successfully deallocated!");
}

Enemy* GetEnemyFromPool(EnemyPool* const pool)
{
    for(int i = 0; i < pool->size; ++i)
    {
        Enemy* e = &(pool->enemies[i]);
        if(!e->active) return e;
        else continue;
    }

    return NULL;
}

void UpdatePooledEnemies(EnemyPool* const pool, ExtraLifePool* const extraLifePool, float deltaTime)
{
    for(int i = 0; i < pool->size; ++i)
    {
        if(!(pool->enemies[i].active)) continue; // save some trouble for the stack by not calling function
        UpdateEnemy(&(pool->enemies[i]), extraLifePool, deltaTime);
    }
}

void DrawPooledEnemies(const EnemyPool* const pool)
{
    for(int i = 0; i < pool->size; ++i)
    {
        if(!(pool->enemies[i].active)) continue;
        DrawEnemy(&(pool->enemies[i]));
    }
}