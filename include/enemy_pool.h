#ifndef ENEMY_POOL_H
#define ENEMY_POOL_H

#include "enemy.h"

typedef struct EnemyPool
{
    EnemyType type;
    Enemy* enemies;
    unsigned int size;
} EnemyPool;

void InitEnemyPool(EnemyPool* const pool, const EnemyType type,  const unsigned int size, const Vector2 startPos,
    Texture2D* const enemySprite, BulletPool* const bulletPool, const unsigned int collisionSide,
    const bool drawCollision);

Enemy* GetEnemyFromPool(EnemyPool* const pool);

void FreeEnemyPool(EnemyPool* pool);


#endif // ENEMY_POOL_H