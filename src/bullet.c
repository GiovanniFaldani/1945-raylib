#include "bullet.h"

void InitBullet(Bullet* const bullet, const int damage, const float speed, const Vector2 startPos, 
    const Vector2 direction, Texture2D* sprite, const unsigned int collisionSide, const bool drawCollision)
{
    // Load behavior vars
    bullet->damage = damage;
    bullet->speed = speed;
    bullet->startPos = startPos;
    bullet->currPos = startPos;
    bullet->direction = direction;

    // load shared sprite
    bullet->sprite = sprite;

    // Make collision box
    bullet->collisionSide = collisionSide;
}

void UpdateBullet(Bullet* const bullet, float deltaTime)
{
    if(!bullet->active) return;

    // If bullet is outside of screen bounds, deactivate and return to pool
}

void DrawBullet(const Bullet* const bullet)
{
    if(!bullet->active) return;

}