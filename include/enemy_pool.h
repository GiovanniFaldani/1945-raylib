#ifndef ENEMY_POOL_H
#define ENEMY_POOL_H

#include "enemy.h"

typedef struct EnemyPool
{
    EnemyType type;
    Enemy* enemies;
    unsigned int size;
} EnemyPool;

void InitEnemyPool(EnemyPool* const pool, const EnemyType type,  const unsigned int size, const unsigned int startHP,
    const unsigned int damage, const float hSpeed, const float vSpeed, const float shotInterval,
    const Vector2 startPos, Texture2D* const enemySprite, SpriteAnimation* const enemyDeath,
    const unsigned int collisionSide, const bool drawCollision, Sound* const shooting, 
    Sound* const explosion, BulletPool* const bulletPool);

void FreeEnemyPool(EnemyPool* pool);

Enemy* GetEnemyFromPool(EnemyPool* const pool);

void UpdatePooledEnemies(EnemyPool* const pool, ExtraLifePool* const extraLifePool, float deltaTime);

void DrawPooledEnemies(const EnemyPool* const pool);

#endif // ENEMY_POOL_H