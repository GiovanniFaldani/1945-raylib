#include "enemy.h"
#include "raymath.h"
#include <stdlib.h>

void InitEnemy(Enemy* const enemy, EnemyType type, BulletPool* const bulletPool, const unsigned int startHP,
    const unsigned int damage, const float hSpeed, const float vSpeed, const float shotInterval,
    const Vector2 startPos, Texture2D* const enemySprite, SpriteAnimation* const death, 
    const unsigned int collisionSide, const bool drawCollision, Sound* const shooting, Sound* const explosion)
{
    // Load behavior vars
    enemy->type = type;
    enemy->startHP = startHP;
    enemy->HP = 0;
    enemy->damage = damage;
    enemy->hSpeed = hSpeed;
    enemy->vSpeed = vSpeed;
    enemy->startPos = startPos;
    enemy->currPos = startPos;

    enemy->deathTimer = 0.f;
    enemy->deathStartedAt = 0.f;
    enemy->invincible = true;

    // Enemy pooling
    enemy->active = false;
    enemy->lifeTime = 0.f;

    // Save references to sprites and animations
    enemy->sprite = enemySprite;
    enemy->death = death;

    // Bullet pooling
    enemy->shotInterval = shotInterval;
    enemy->shotCooldown = shotInterval;
    enemy->bulletPool = bulletPool;

    // Make Collision
    enemy->collisionSide = collisionSide;
    enemy->collision = (Rectangle){
        startPos.x + (0.5f * ENEMY_SPRITE_SIDE) - floorf(0.5f * collisionSide), 
        startPos.y + (0.5f * ENEMY_SPRITE_SIDE) - floorf(0.5f * collisionSide), 
        collisionSide, 
        collisionSide
    };
    enemy->drawCollision = drawCollision;

    enemy->shooting = shooting;
    enemy->explosion = explosion;
}

void SpawnEnemy(Enemy* const enemy, const Vector2 position, const float lifeTime)
{
    if(enemy->active) return;

    enemy->HP = enemy->startHP;
    enemy->currPos = position;
    enemy->lifeTime = lifeTime;
    enemy->active = true;

    // Re-attach collision to enemy
    enemy->collision = (Rectangle){
        enemy->currPos.x + (0.5f * ENEMY_SPRITE_SIDE) - floorf(0.5f * enemy->collisionSide), 
        enemy->currPos.y + (0.5f * ENEMY_SPRITE_SIDE) - floorf(0.5f * enemy->collisionSide), 
        enemy->collisionSide, 
        enemy->collisionSide
    };
}

void UpdateEnemy(Enemy* const enemy, ExtraLifePool* const extraLifePool, float deltaTime)
{
    if(!enemy->active) return;

    if (enemy->deathTimer > 0)
    {
        // update animation timer 
        enemy->deathTimer -= deltaTime;

        // move collision elsewhere while exploding
        enemy->collision = (Rectangle){
            enemy->startPos.x, 
            enemy->startPos.y, 
            enemy->collisionSide, 
            enemy->collisionSide
        };

        if(enemy->deathTimer <= 0)
        {
            if(rand() % 100 < EXTRALIFE_SPAWN_CHANCE) 
            {
                // Get extra life from pool and spawn
                ExtraLife* l = GetExtraLifeFromPool(extraLifePool);
                if (l != NULL)
                {
                    SpawnExtraLife(l, enemy->currPos, 200.f, 5.f);
                }
            }
            DeactivateEnemy(enemy, false);
        }
    }
    else if(enemy->lifeTime > 0)
    {
        enemy->lifeTime -= deltaTime;

        // movement
        Vector2 direction = (Vector2){0, 0};
        switch (enemy->type)
        {
            case FlyStraight:
                direction = (Vector2){0, 1};
                enemy->currPos.y += enemy->vSpeed * deltaTime;
                break;
            case FlyDiagonalR:
                direction = (Vector2){1, 1};
                Vector2Normalize(direction);
                enemy->currPos.x += enemy->hSpeed * deltaTime;
                enemy->currPos.y += enemy->vSpeed * deltaTime;
                break;
            case FlyDiagonalL:
                direction = (Vector2){-1, 1};
                Vector2Normalize(direction);
                enemy->currPos.x -= enemy->hSpeed * deltaTime;
                enemy->currPos.y += enemy->vSpeed * deltaTime;
                break;
            case Boss:
                // TODO set boss entrance behavior and normal behavior
                break;
            default:
                break;
        }

        // shooting code
        if(enemy->shotCooldown > 0)
        {
            enemy->shotCooldown -= deltaTime;
            if(enemy->shotCooldown <= 0)
            {
                Bullet* b = GetBulletFromPool(enemy->bulletPool);
                // if pool is empty, do nothing
                if(b != NULL) 
                {
                    // Evil math to make things look centered
                    Vector2 shotOrigin = {
                        enemy->currPos.x + ceilf(0.5f * ENEMY_SPRITE_SIDE) - floorf(0.5f * BULLET_SPRITE_SIDE),
                        enemy->currPos.y - 8
                    };

                    PlaySound(*(enemy->shooting));
                    ShootBullet(b, shotOrigin, direction,
                        enemy->damage, 500.f, 2.f);
                        enemy->shotCooldown = enemy->shotInterval;
                }
            }
        }

        if(enemy->lifeTime <= 0)
        {
            DeactivateEnemy(enemy, false);
        }

        // Update collision
        enemy->collision.x = enemy->currPos.x + (0.5f * ENEMY_SPRITE_SIDE) - floorf(0.5f * enemy->collisionSide);
        enemy->collision.y = enemy->currPos.y + (0.5f * ENEMY_SPRITE_SIDE) - floorf(0.5f * enemy->collisionSide);
    }
}

void EnemyTakeDamage(Enemy* const enemy, const unsigned int damage)
{
    if(!enemy->active) return;

    if(enemy->HP <= damage) 
    { 
        enemy->HP = 0;
        EnemyDeath(enemy);
    }
    else enemy->HP -= damage;
}

void EnemyDeath(Enemy* const enemy)
{
    if(!enemy->active) return;
    PlaySound(*(enemy->explosion));
    enemy->deathStartedAt = GetTime();
    enemy->deathTimer = 0.3f; // 6f of explosion animated at 20fps
}

void DrawEnemy(const Enemy* const enemy)
{
    if(!enemy->active) return;
    Rectangle dest = { enemy->currPos.x, enemy->currPos.y, ENEMY_SPRITE_SIDE, ENEMY_SPRITE_SIDE };
    Vector2 origin = { 0, 0 };

    if(enemy->deathTimer > 0)
    {
        DrawSpriteAnimationProAtTime(enemy->death, enemy->deathStartedAt, dest, origin, 0, WHITE);
    }
    else
    {
        DrawStaticSprite(enemy->sprite, dest, origin, 0, WHITE);
        if (enemy->drawCollision)
            DrawRectangleLines(enemy->collision.x, enemy->collision.y, enemy->collisionSide, enemy->collisionSide, DARKBLUE);
    }
}

void DeactivateEnemy(Enemy* const enemy, bool gameOver)
{
    enemy->active = false;
    enemy->currPos = enemy->startPos;

    // decrease enemy count
    if(gameOver) return;
    switch (enemy->type)
    {
        case FlyStraight:
            flyStraightSpawnCount--;
            TraceLog(LOG_INFO, "FlyStraight Enemy count: %d", flyStraightSpawnCount);
            break;
        case FlyDiagonalR:
            flyDiagonalRSpawnCount--;
            TraceLog(LOG_INFO, "FlyDiagonalR Enemy count: %d", flyDiagonalRSpawnCount);
            break;
        case FlyDiagonalL:
            flyDiagonalLSpawnCount--;
            TraceLog(LOG_INFO, "FlyDiagonalL Enemy count: %d", flyDiagonalLSpawnCount);
            break;
        case Boss:
            bossSpawnCount--;
            break;
    }
}
