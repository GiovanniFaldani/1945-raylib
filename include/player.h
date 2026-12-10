#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "sprites.h"
#include "bullet_pool.h"
#include <stdbool.h>

#define PLAYER_SPRITE_SIDE 65

extern int gameOver;

typedef struct Player
{
    // Base parameters
    unsigned int HP;
    unsigned int lives;
    unsigned int score;
    unsigned int damage;
    float hSpeed;
    float vSpeed;
    Vector2 startPos;
    Vector2 currPos;
    
    // States and animations
    float deathTimer;
    float deathStartedAt;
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

    // sound
    Sound shooting;
    Sound explosion;
} Player;

void InitPlayer(Player* const player, const Image* const atlas, const unsigned int lives,
    const float hSpeed, const float vSpeed, const Vector2 startPos, 
    const unsigned int collisionSide, const bool drawCollision);

void FreePlayer(Player* player);

void UpdatePlayer(Player* const player, const float deltaTime);

void PlayerScoreUp(Player* const player, const unsigned int score);

void PlayerExtraLife(Player* const player);

void PlayerTakeDamage(Player* const player, const unsigned int damage);

void PlayerDeath(Player* const player);

void DrawPlayer(Player* const player);

#endif // PLAYER_H