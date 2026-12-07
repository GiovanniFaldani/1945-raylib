#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "sprites.h"
#include "bullet_pool.h"
#include <stdbool.h>

#define PLAYER_SPRITE_SIDE 65

typedef struct Player
{
    // Base parameters
    unsigned int lives;
    unsigned int damage;
    float hSpeed;
    float vSpeed;
    Vector2 startPos;
    Vector2 currPos;
    
    // States and animations
    float deathTimer;
    float spawnTimer;
    bool invincible;

    SpriteAnimation idle;
    SpriteAnimation death;
    SpriteAnimation spawn;
    Texture2D bulletSprite;

    // bullet pooling
    float shotInterval;
    float shotCooldown;
    BulletPool bulletPool;

    // collisions
    unsigned int collisionSide;
    Rectangle collision;
    bool drawCollision;
} Player;

void InitPlayer(Player* const player, const Image* const atlas, const unsigned int lives,
    const float hSpeed, const float vSpeed, const Vector2 startPos, 
    const unsigned int collisionSide, const bool drawCollision);

void FreePlayer(Player* player);

void HandleInput(Player* const player, const float deltaTime);

void DrawPlayer(Player* const player);

#endif // PLAYER_H