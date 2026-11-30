#ifndef BULLET_H
#define BULLET_H

#include "raylib.h"

typedef struct Bullet
{
    // Base parameters
    int damage;
    float speed;
    Vector2 direction;

    // Collision


} Bullet;

void InitBullet();

void FreeBullet();

void UpdateBullet();

void DrawBullet();

#endif // BULLET_H