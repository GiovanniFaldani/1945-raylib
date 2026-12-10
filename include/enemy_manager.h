#ifndef ENEMY_MANAGER_H
#define ENEMY_MANAGER_H

#include "bullet_pool.h"
#include "enemy_pool.h"

// Use a struct to init and hold all enemy pools and sprites of different types and the total enemy bullet pool
typedef struct EnemyData
{
    // pools
    BulletPool bulletPool;
    EnemyPool flyStraightEnemies;
    EnemyPool flyDiagonalREnemies;
    EnemyPool flyDiagonalLEnemies;
    EnemyPool bossEnemies;

    // sprites
    Texture2D bulletSprite;
    Texture2D flyStraightSprite;
    Texture2D flyDiagonalRSprite;
    Texture2D flyDiagonalLSprite;
    Texture2D bossSprite;
    SpriteAnimation death;
    SpriteAnimation bossDeath;

    // Spawn timers
    float flyStraightSpawnInterval;
    float flyStraightSpawnCooldown;

    float flyDiagonalRSpawnInterval;
    float flyDiagonalRSpawnCooldown;

    float flyDiagonalLSpawnInterval;
    float flyDiagonalLSpawnCooldown;

    float bossSpawnInterval;
    float bossSpawnCooldown;

    // sound
    Sound shooting;
    Sound explosion;

} EnemyData;

void InitEnemyData(EnemyData* const data, const Image* const atlas);

void FreeEnemyData(EnemyData* data);

void UpdateEnemyData(EnemyData* const data, ExtraLifePool* const extraLifePool, float deltaTime);

void DrawEnemyData(const EnemyData* const data);

void DeactivateAllEnemies(EnemyData* const enemyData);

#endif // ENEMY_MANAGER_H