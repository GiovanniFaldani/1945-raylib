#ifndef BULLET_POOL_H
#define BULLET_POOL_H

#include "bullet.h"

typedef struct BulletPool
{
    Bullet* bullets;
    unsigned int size;
} BulletPool;

void InitBulletPool(BulletPool* const pool, const unsigned int size, const Vector2 startPos,
    Texture2D* sprite, const unsigned int collisionSide, const bool drawCollision);

void FreeBulletPool(BulletPool* pool);

Bullet* GetBulletFromPool(BulletPool* const pool);

void UpdatePooledBullets(BulletPool* const pool, float deltaTime);

void DrawPooledBullets(const BulletPool* const pool);

#endif // BULLET_POOL_H