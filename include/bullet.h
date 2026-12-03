#ifndef BULLET_H
#define BULLET_H

#include "raylib.h"
#include <stdbool.h>

typedef struct Bullet
{
    // Base parameters
    int damage;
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

    // Switch for pooling
    bool active;
} Bullet;

void InitBullet(Bullet* const bullet, const int damage, const float speed, const Vector2 startPos, 
    const Vector2 direction, Texture2D* sprite, const unsigned int collisionSide, const bool drawCollision);

void UpdateBullet(Bullet* const bullet, float deltaTime);

void DrawBullet(const Bullet* const bullet);

#endif // BULLET_H