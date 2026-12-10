#include "enemy_manager.h"
#include <stdlib.h>
#include <time.h>

void InitEnemyData(EnemyData* const data, const Image* const atlas)
{
    // set random seed (program wide)
    srand((unsigned)time(NULL));

    // maybe consider making a different pool for boss bullets

    // load sounds, sprites and animations first
    data->bulletSprite = SelectSprite(atlas, 
        (Rectangle){268, 103, BULLET_SPRITE_SIDE, BULLET_SPRITE_SIDE});

    data->death = CreateSpriteAnimation(atlas, 20, (Rectangle[]) {
        (Rectangle){70, 169, ENEMY_SPRITE_SIDE, ENEMY_SPRITE_SIDE},
        (Rectangle){103, 169, ENEMY_SPRITE_SIDE, ENEMY_SPRITE_SIDE},
        (Rectangle){136, 169, ENEMY_SPRITE_SIDE, ENEMY_SPRITE_SIDE},
        (Rectangle){169, 169, ENEMY_SPRITE_SIDE, ENEMY_SPRITE_SIDE},
        (Rectangle){202, 169, ENEMY_SPRITE_SIDE, ENEMY_SPRITE_SIDE},
        (Rectangle){235, 169, ENEMY_SPRITE_SIDE, ENEMY_SPRITE_SIDE},
    }, 6);

    data->flyStraightSprite = SelectSprite(atlas,
        (Rectangle){70, 466, ENEMY_SPRITE_SIDE, ENEMY_SPRITE_SIDE});

    data->flyDiagonalRSprite = SelectSprite(atlas,
        (Rectangle){37, 4, ENEMY_SPRITE_SIDE, ENEMY_SPRITE_SIDE});

    data->flyDiagonalLSprite = SelectSprite(atlas,
        (Rectangle){235, 4, ENEMY_SPRITE_SIDE, ENEMY_SPRITE_SIDE});

    data->shooting = LoadSound("assets/audio/snd_explosion1.wav");
    data->explosion = LoadSound("assets/audio/snd_explosion2.wav");

    // Initialize pools
    InitBulletPool(&(data->bulletPool), 50, (Vector2){-10000, 10000}, &(data->bulletSprite), 16, false);

    InitEnemyPool(&(data->flyStraightEnemies), FlyStraight, 5, 1, 1, 50.f, 50.f, 2.f,
        (Vector2){-10000, -10000}, &(data->flyStraightSprite), &(data->death), ENEMY_SPRITE_SIDE, false,
        &(data->shooting), &(data->explosion), &(data->bulletPool));

    InitEnemyPool(&(data->flyDiagonalREnemies), FlyDiagonalR, 2, 1, 1, 100.f, 100.f, 1.5f,
        (Vector2){-10000, -10000}, &(data->flyDiagonalRSprite), &(data->death), ENEMY_SPRITE_SIDE, false,
        &(data->shooting), &(data->explosion), &(data->bulletPool));
    
    InitEnemyPool(&(data->flyDiagonalLEnemies), FlyDiagonalL, 2, 1, 1, 100.f, 100.f, 1.5f,
        (Vector2){-10000, -10000}, &(data->flyDiagonalLSprite), &(data->death), ENEMY_SPRITE_SIDE, false,
        &(data->shooting), &(data->explosion), &(data->bulletPool));

    data->bossEnemies.size = 0;


    data->flyStraightSpawnInterval = 1.1f;
    data->flyStraightSpawnCooldown = 1.1f;

    data->flyDiagonalRSpawnInterval = 3.f;
    data->flyDiagonalRSpawnCooldown = 3.f;

    data->flyDiagonalLSpawnInterval = 3.f;
    data->flyDiagonalLSpawnCooldown = 3.f;

}

void FreeEnemyData(EnemyData* data)
{
    FreeBulletPool(&(data->bulletPool));
    
    FreeEnemyPool(&(data->flyStraightEnemies));
    FreeEnemyPool(&(data->flyDiagonalREnemies));
    FreeEnemyPool(&(data->flyDiagonalLEnemies));
    FreeEnemyPool(&(data->bossEnemies));

    UnloadTexture(data->bulletSprite);
    UnloadTexture(data->flyStraightSprite);
    UnloadTexture(data->flyDiagonalRSprite);
    UnloadTexture(data->flyDiagonalLSprite);
    UnloadTexture(data->bossSprite);

    DisposeSpriteAnimation(&(data->death));
    DisposeSpriteAnimation(&(data->bossDeath));
}

void UpdateEnemyData(EnemyData* const data, ExtraLifePool* const extraLifePool, float deltaTime)
{
    // Spawn Fly straight enemies
    if(data->flyStraightSpawnCooldown > 0)
    {
        data->flyStraightSpawnCooldown -= deltaTime;
        if(data->flyStraightSpawnCooldown <= 0 && flyStraightSpawnCount >= 1)
        {
            // randomize spawn times by +- 1s
            data->flyStraightSpawnCooldown = data->flyStraightSpawnInterval + (rand() % 3 - 1);
            Enemy* e = GetEnemyFromPool(&(data->flyStraightEnemies));
            if(e != NULL)
            {
                // randomize spawn locations
                Vector2 spawnPos = (Vector2){ rand() % (450 - 50 + 1) + 50, -32 };
                SpawnEnemy(e, spawnPos, 15.f);
            }
        }
    }

    // Spawn Fly Diagonal R enemies
    if(data->flyDiagonalRSpawnCooldown > 0)
    {
        data->flyDiagonalRSpawnCooldown -= deltaTime;
        if(data->flyDiagonalRSpawnCooldown <= 0 && flyDiagonalRSpawnCount >= 1)
        {
            // randomize spawn times by +- 1s
            data->flyDiagonalRSpawnCooldown = data->flyDiagonalRSpawnInterval + (rand() % 3 - 1);
            Enemy* e = GetEnemyFromPool(&(data->flyDiagonalREnemies));
            if(e != NULL)
            {
                // randomize spawn locations
                Vector2 spawnPos = (Vector2){ rand() % (100 - 20 + 1) + 20, -32 };
                SpawnEnemy(e, spawnPos, 15.f);
            }
        }
    }

    // Spawn Fly Diagonal L enemies
    if(data->flyDiagonalLSpawnCooldown > 0)
    {
        data->flyDiagonalLSpawnCooldown -= deltaTime;
        if(data->flyDiagonalLSpawnCooldown <= 0 && flyDiagonalLSpawnCount >= 1)
        {
            // randomize spawn times by +- 1s
            data->flyDiagonalLSpawnCooldown = data->flyDiagonalLSpawnInterval + (rand() % 3 - 1);
            Enemy* e = GetEnemyFromPool(&(data->flyDiagonalLEnemies));
            if(e != NULL)
            {
                // randomize spawn locations
                Vector2 spawnPos = (Vector2){ rand() % (420 - 150 + 1) + 420, -32 };
                SpawnEnemy(e, spawnPos, 15.f);
            }
        }
    }

    UpdatePooledEnemies(&(data->flyStraightEnemies), extraLifePool, deltaTime);
    UpdatePooledEnemies(&(data->flyDiagonalREnemies), extraLifePool, deltaTime);
    UpdatePooledEnemies(&(data->flyDiagonalLEnemies), extraLifePool, deltaTime);

    UpdatePooledBullets(&(data->bulletPool), deltaTime);
}

void DrawEnemyData(const EnemyData* const data)
{
    DrawPooledEnemies(&(data->flyStraightEnemies));
    DrawPooledEnemies(&(data->flyDiagonalREnemies));
    DrawPooledEnemies(&(data->flyDiagonalLEnemies));

    DrawPooledBullets(&(data->bulletPool));
}

void DeactivateAllEnemies(EnemyData* const enemyData)
{
    for(int i = 0; i < enemyData->flyStraightEnemies.size; ++i)
    {
        DeactivateEnemy(&(enemyData->flyStraightEnemies.enemies[i]), true);
    }

    for(int i = 0; i < enemyData->flyDiagonalREnemies.size; ++i)
    {
        DeactivateEnemy(&(enemyData->flyDiagonalREnemies.enemies[i]), true);
    }

    for(int i = 0; i < enemyData->flyDiagonalLEnemies.size; ++i)
    {
        DeactivateEnemy(&(enemyData->flyDiagonalLEnemies.enemies[i]), true);
    }

    for(int i = 0; i < enemyData->bossEnemies.size; ++i)
    {
        DeactivateEnemy(&(enemyData->bossEnemies.enemies[i]), true);
    }
}