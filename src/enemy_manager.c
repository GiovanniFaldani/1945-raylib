#include "enemy_manager.h"
#include <stdlib.h>
#include <time.h>

void InitEnemyData(EnemyData* const data, const Image* const atlas)
{
    // set random seed
    srand((unsigned)time(NULL));

    // maybe consider making a different pool for boss bullets

    // TODO start with just normal FlyStraight Enemies

    // load sprites and animations first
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


    // Initialize pools
    InitBulletPool(&(data->bullets), 50, (Vector2){-10000, 10000}, &(data->bulletSprite), 16, true);

    InitEnemyPool(&(data->flyStraightEnemies), FlyStraight, 20, 1, 1, 100.f, 100.f, 1.f,
        (Vector2){-10000, -10000}, &(data->flyStraightSprite), &(data->death), ENEMY_SPRITE_SIDE, true,
        &(data->bullets));

    data->flyStraightSpawnCount = 20;
    data->flyStraightSpawnInterval = 5.f;
    data->flyStraightSpawnCooldown = 5.f;

}

void FreeEnemyData(EnemyData* data)
{
    FreeBulletPool(&(data->bullets));
    
    FreeEnemyPool(&(data->flyStraightEnemies));
    FreeEnemyPool(&(data->flyDiagonalREnemies));
    FreeEnemyPool(&(data->flyDiagonalLEnemies));
    FreeEnemyPool(&(data->bossEnemies));

    DisposeSpriteAnimation(&(data->death));
    DisposeSpriteAnimation(&(data->bossDeath));
}

void UpdateEnemyData(EnemyData* const data, float deltaTime)
{
    // Spawn Fly straight enemies
    if(data->flyStraightSpawnCooldown > 0)
    {
        data->flyStraightSpawnCooldown -= deltaTime;
        if(data->flyStraightSpawnCooldown <= 0)
        {
            Enemy* e = GetEnemyFromPool(&(data->flyStraightEnemies));
            if(e != NULL)
            {
                Vector2 spawnPos = (Vector2){ rand() % (450 - 50 + 1) + 50, -32 };
                SpawnEnemy(e, spawnPos, 10.f);
                data->flyStraightSpawnCooldown = data->flyStraightSpawnInterval;
            }
        }
    }

    UpdatePooledEnemies(&(data->flyStraightEnemies), deltaTime);

    UpdatePooledBullets(&(data->bullets), deltaTime);
}

void DrawEnemyData(const EnemyData* const data)
{
    DrawPooledEnemies(&(data->flyStraightEnemies));

    DrawPooledBullets(&(data->bullets));
}