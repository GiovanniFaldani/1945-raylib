#include "bullet.h"
#include "sprites.h"
#include "raymath.h"

void InitBullet(Bullet* const bullet, const Vector2 startPos, 
    Texture2D* const sprite, const unsigned int collisionSide, const bool drawCollision)
{
    // Load behavior vars
    bullet->startPos = startPos;
    bullet->currPos = startPos;
    bullet->damage = 0;
    bullet->speed = 0.f;

    // load shared sprite
    bullet->sprite = sprite;

    // Make collision box
    bullet->collisionSide = collisionSide;
    bullet->collision = (Rectangle){
        startPos.x + (0.5f * BULLET_SPRITE_SIDE) - floorf(0.5f * collisionSide), 
        startPos.y + (0.5f * BULLET_SPRITE_SIDE) - floorf(0.5f * collisionSide), 
        collisionSide, 
        collisionSide
    };
    bullet->drawCollision = drawCollision;

    // Pooling
    bullet->active = false;
    bullet->lifeTime = 0.f;
}

void ShootBullet(Bullet* const bullet, const Vector2 origin, const Vector2 direction, 
    const unsigned int damage, const float speed, const float lifeTime)
{
    if(bullet->active) return;
    
    bullet->direction = Vector2Normalize(direction);
    bullet->currPos = origin;
    bullet->damage = damage;
    bullet->speed = speed;
    bullet->lifeTime = lifeTime;
    bullet->active = true;
}

void UpdateBullet(Bullet* const bullet, float deltaTime)
{
    if(!bullet->active) return;

    bullet->lifeTime -= deltaTime;
    bullet->currPos.x += bullet->direction.x * bullet->speed * deltaTime;
    bullet->currPos.y += bullet->direction.y * bullet->speed * deltaTime;

    // update collision
    bullet->collision.x = bullet->currPos.x + (0.5f * BULLET_SPRITE_SIDE) - floorf(0.5f * bullet->collisionSide);
    bullet->collision.y = bullet->currPos.y + (0.5f * BULLET_SPRITE_SIDE) - floorf(0.5f * bullet->collisionSide);

    // lifeTime check to deactivate bullet and retun to pool
    if(bullet->lifeTime <= 0)
    {
       DeactivateBullet(bullet);
    }
}

void DrawBullet(const Bullet* const bullet)
{
    if(!bullet->active) return;

    Rectangle dest = { bullet->currPos.x, bullet->currPos.y, BULLET_SPRITE_SIDE, BULLET_SPRITE_SIDE };
    Vector2 origin = { 0, 0 };

    DrawStaticSprite(bullet->sprite, dest, origin, 0, WHITE);
    if (bullet->drawCollision)
        DrawRectangleLines(bullet->collision.x, bullet->collision.y, bullet->collisionSide, bullet->collisionSide, RED);
}

void DeactivateBullet(Bullet* const bullet)
{
    bullet->currPos = bullet->startPos;
    bullet->active = false;
}
