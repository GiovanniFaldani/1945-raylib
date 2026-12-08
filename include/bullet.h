#ifndef BULLET_H
#define BULLET_H

#include "raylib.h"
#include <stdbool.h>

#define BULLET_SPRITE_SIDE 32

typedef struct Bullet
{
    // Base parameters
    unsigned int damage;
    float speed;
    Vector2 startPos;
    Vector2 currPos;
    Vector2 direction;

    // Sprite
    Texture2D* sprite;

    // Collision
    unsigned int collisionSide;
    Rectangle collision;
    bool drawCollision;

    // Pooling
    bool active;
    float lifeTime;
} Bullet;

void InitBullet(Bullet* const bullet, const Vector2 startPos, 
    Texture2D* const sprite, const unsigned int collisionSide, const bool drawCollision);

void ShootBullet(Bullet* const bullet, const Vector2 origin, const Vector2 direction, 
    const unsigned int damage, const float speed, const float lifeTime);

void UpdateBullet(Bullet* const bullet, float deltaTime);

void DrawBullet(const Bullet* const bullet);

void DeactivateBullet(Bullet* const bullet);

#endif // BULLET_H