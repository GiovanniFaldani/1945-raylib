#ifndef ENEMY_H
#define ENEMY_H

#include "raylib.h"
#include "sprites.h"
#include "bullet_pool.h"
#include "extralife.h"
#include <stdbool.h>

#define ENEMY_SPRITE_SIDE 32
#define BOSS_SPRITE_SIDE 98

// Global counter of enemy spawns
extern int flyStraightSpawnCount;
extern int flyDiagonalRSpawnCount;
extern int flyDiagonalLSpawnCount;
extern int bossSpawnCount;

typedef enum EnemyType
{
    FlyStraight,
    FlyDiagonalR,
    FlyDiagonalL,
    Boss
} EnemyType;

typedef struct Enemy
{
    // Base parameters
    EnemyType type;
    unsigned int startHP;
    unsigned int HP;
    unsigned int damage;
    float hSpeed;
    float vSpeed;
    Vector2 startPos;
    Vector2 currPos;
    
    // States and shared animations
    float deathTimer;
    float deathStartedAt;
    bool invincible;

    Texture2D* sprite;
    SpriteAnimation* death;

    // Enemy pooling
    bool active;
    float lifeTime;

    // Bullet pooling (using a single shared pool across enemies)
    float shotInterval;
    float shotCooldown;
    BulletPool* bulletPool;

    // collisions
    unsigned int collisionSide;
    Rectangle collision;
    bool drawCollision;

    // sound
    Sound* shooting;
    Sound* explosion;
} Enemy;

void InitEnemy(Enemy* const enemy, EnemyType type, BulletPool* const bulletPool, const unsigned int startHP,
    const unsigned int damage, const float hSpeed, const float vSpeed, const float shotInterval,
    const Vector2 startPos, Texture2D* const enemySprite, SpriteAnimation* const death, 
    const unsigned int collisionSide, const bool drawCollision, Sound* const shooting, Sound* const explosion);

void SpawnEnemy(Enemy* const enemy, const Vector2 position, const float lifeTime);

void UpdateEnemy(Enemy* const enemy, ExtraLifePool* const extraLifePool, float deltaTime);

void EnemyTakeDamage(Enemy* const enemy, const unsigned int damage);

void EnemyDeath(Enemy* const enemy);

void DrawEnemy(const Enemy* const enemy);

void DeactivateEnemy(Enemy* const enemy, bool gameOver);

#endif // ENEMY_H