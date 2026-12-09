#ifndef ENEMY_MANAGER_H
#define ENEMY_MANAGER_H

#include "bullet_pool.h"
#include "enemy_pool.h"

// TODO Use a struct to init and hold all enemy pools and sprites of different types and the total enemy bullet pool

typedef struct EnemyData
{
    // pools
    BulletPool bullets;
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

    // Spawn counts and timers
    unsigned int flyStraightSpawnCount;
    float flyStraightSpawnInterval;
    float flyStraightSpawnCooldown;

    unsigned int flyDiagonalRSpawnCount;
    float flyDiagonalRSpawnInterval;
    float flyDiagonalRSpawnCooldown;

    unsigned int flyDiagonalLSpawnCount;
    float flyDiagonalLSpawnInterval;
    float flyDiagonalLSpawnCooldown;

    unsigned int bossSpawnCount;
    float bossSpawnInterval;
    float bossSpawnCooldown;

} EnemyData;

void InitEnemyData(EnemyData* const data, const Image* const atlas);

void FreeEnemyData(EnemyData* data);

void UpdateEnemyData(EnemyData* const data, float deltaTime);

void DrawEnemyData(const EnemyData* const data);

#endif // ENEMY_MANAGER_H