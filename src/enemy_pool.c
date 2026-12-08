#include "enemy_pool.h"
#include <stdlib.h>

void InitEnemyPool(EnemyPool* const pool, const EnemyType type,  const unsigned int size, const Vector2 startPos,
    Texture2D* const enemySprite, BulletPool* const bulletPool, const unsigned int collisionSide,
    const bool drawCollision)
{
    // TODO init the given size of enemies of given type

}

Enemy* GetEnemyFromPool(EnemyPool* const pool)
{
    return NULL;
}

void FreeEnemyPool(EnemyPool* pool)
{

}