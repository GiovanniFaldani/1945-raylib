#include "player.h"
#include "raymath.h"
#include <stdlib.h>

void InitPlayer(Player* const player, const Image* const atlas, const unsigned int lives,
    const float hSpeed, const float vSpeed, const Vector2 startPos,
    const unsigned int collisionSide, const bool drawCollision)
{
    // Load behavior vars
    player->HP = 3;
    player->lives = lives;
    player->score = 0;
    player->damage = 1;
    player->hSpeed = hSpeed;
    player->vSpeed = vSpeed;
    player->startPos = startPos;
    player->currPos = startPos;

    player->deathTimer = 0.f;
    player->spawnTimer = 1.f;
    player->invincible = true;

    // Make collision box
    player->collisionSide = collisionSide;
    player->collision = (Rectangle) {
        // This is some stupid rounding error thing with floats but floorf makes the collision centered :)
        startPos.x + (0.5f * PLAYER_SPRITE_SIDE) - floorf(0.5f * collisionSide), 
        startPos.y + (0.5f * PLAYER_SPRITE_SIDE) - floorf(0.5f * collisionSide), 
        collisionSide, 
        collisionSide
    };
    player->drawCollision = drawCollision;

    // Load animation data
    player->idle = CreateSpriteAnimation(atlas, 18, (Rectangle[]) {
		(Rectangle){4, 400, PLAYER_SPRITE_SIDE, PLAYER_SPRITE_SIDE},
		(Rectangle){70, 400, PLAYER_SPRITE_SIDE, PLAYER_SPRITE_SIDE},
		(Rectangle){136, 400, PLAYER_SPRITE_SIDE, PLAYER_SPRITE_SIDE},
	}, 3);

    player->death = CreateSpriteAnimation(atlas, 20, (Rectangle[]) {
        (Rectangle){4, 301, PLAYER_SPRITE_SIDE, PLAYER_SPRITE_SIDE},
        (Rectangle){70, 301, PLAYER_SPRITE_SIDE, PLAYER_SPRITE_SIDE},
        (Rectangle){136, 301, PLAYER_SPRITE_SIDE, PLAYER_SPRITE_SIDE},
        (Rectangle){202, 301, PLAYER_SPRITE_SIDE, PLAYER_SPRITE_SIDE},
        (Rectangle){268, 301, PLAYER_SPRITE_SIDE, PLAYER_SPRITE_SIDE},
        (Rectangle){334, 301, PLAYER_SPRITE_SIDE, PLAYER_SPRITE_SIDE},
        (Rectangle){400, 301, PLAYER_SPRITE_SIDE, PLAYER_SPRITE_SIDE},
    }, 7);

    player->spawn = CreateSpriteAnimation(atlas, 30, (Rectangle[]) {
        (Rectangle){136, 400, PLAYER_SPRITE_SIDE, PLAYER_SPRITE_SIDE},
        (Rectangle){202, 400, PLAYER_SPRITE_SIDE, PLAYER_SPRITE_SIDE},
    }, 2);

    // init player bullet pool
    player->shotInterval = 0.2f;
    player->shotCooldown = 0.f;
    player->bulletSprite = SelectSprite(atlas, 
        (Rectangle){4, 169, BULLET_SPRITE_SIDE, BULLET_SPRITE_SIDE});
    
    const unsigned int bulletCollisionSide = 16;
    InitBulletPool(&(player->bulletPool), 20, (Vector2){10000, 10000}, &(player->bulletSprite),
        bulletCollisionSide, player->drawCollision);

    // Load sounds
    player->shooting = LoadSound("assets/extra/Explosion1.wav");
    player->explosion = LoadSound("assets/audio/snd_explosion2.wav");

    if(player->shooting.frameCount == 0 || player->explosion.frameCount == 0)
    {
        TraceLog(LOG_FATAL, "Could not locate sound assets!");
        exit(-5);
    }
}

void FreePlayer(Player* player)
{
    // Free player bullet pool
    FreeBulletPool(&(player->bulletPool));

    // Free animation data
    UnloadTexture(player->bulletSprite);

    DisposeSpriteAnimation(&(player->idle));
    DisposeSpriteAnimation(&(player->death));
    DisposeSpriteAnimation(&(player->spawn));

    // Free sound data
    UnloadSound(player->shooting);
    UnloadSound(player->explosion);

    TraceLog(LOG_INFO, "Player successfully deallocated!");
}

void UpdatePlayer(Player* const player, const float deltaTime)
{
    if(player->lives == 0) 
    {
        player->invincible = true;
        gameOver = 1;
        return; // No more lives, game over
    }

    else if(player->deathTimer > 0) // animation duration for 1 full cycle of explosion anim = 7/20 = 0,35s
    {
        // Accept no input and decrease timer
        player->deathTimer -= deltaTime;
        if (player->deathTimer <= 0) // Death animation over, reset position to start and respawn
        {
            player->lives--;
            player->HP = 3;
            player->currPos.x = player->startPos.x;
            player->currPos.y = player->startPos.y;
            player->spawnTimer = 1.f;
            TraceLog(LOG_INFO, "Player died, current lives: %d", player->lives);
        }
    }
    else if(player->spawnTimer > 0)
    {
        // Move player into screen from startPos and allow no control
        player->currPos.y -= 100.f * deltaTime;
        // decrease timer
        player->spawnTimer -= deltaTime;
        
        // when done, re-enable collision checking
        if (player->spawnTimer <= 0) player->invincible = false;
    }
    else
    {
        // Movement input handling
        if(IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
            player->currPos.x -= player->hSpeed * deltaTime;
        if(IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
            player->currPos.x += player->hSpeed * deltaTime;
        if(IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
            player->currPos.y -= player->vSpeed * deltaTime;
        if(IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
            player->currPos.y += player->vSpeed * deltaTime;

        // Check screen bounds and override player position
        if(player->currPos.x < 0) 
            player->currPos.x = 0;
        if(player->currPos.x > GetScreenWidth() - PLAYER_SPRITE_SIDE)
            player->currPos.x = GetScreenWidth() - PLAYER_SPRITE_SIDE;
        if(player->currPos.y < 0) 
            player->currPos.y = 0;
        if(player->currPos.y > GetScreenHeight() - 100 - PLAYER_SPRITE_SIDE)
            player->currPos.y = GetScreenHeight() - 100 - PLAYER_SPRITE_SIDE;


        // Shooting input handling
        if(player->shotCooldown <= 0)
        {
            if(IsKeyDown(KEY_SPACE))
            {
                Bullet* b = GetBulletFromPool(&(player->bulletPool));
                // if pool is empty, do nothing
                if(b != NULL) 
                {
                    // Evil math to make things look centered
                    Vector2 shotOrigin = {
                        player->currPos.x + ceilf(0.5f * PLAYER_SPRITE_SIDE) - floorf(0.5f * BULLET_SPRITE_SIDE),
                        player->currPos.y + 10
                    };

                    PlaySound(player->shooting);
                    ShootBullet(b, shotOrigin, (Vector2){0, -1},
                        player->damage, 1000.f, 2.f);
                        player->shotCooldown = player->shotInterval;
                }
            }
        }
        else
        {
            player->shotCooldown -= deltaTime;
        }
    }

    // Update collision position
    player->collision.x = player->currPos.x + (0.5f * PLAYER_SPRITE_SIDE) - floorf(0.5f * player->collisionSide);
    player->collision.y = player->currPos.y + (0.5f * PLAYER_SPRITE_SIDE) - floorf(0.5f * player->collisionSide);

    // Bullet update
    UpdatePooledBullets(&(player->bulletPool), deltaTime);
}

void PlayerScoreUp(Player* const player, const unsigned int score)
{
    player->score += score;
}

void PlayerExtraLife(Player* const player)
{
    if(player->lives < 6) player->lives++;
}

void PlayerTakeDamage(Player* const player, const unsigned int damage)
{
    // reduce HP and TODO maybe play blinking animation
    if(player->HP <= damage) 
    {
        player->HP = 0;
        PlayerDeath(player);
    }
    else player->HP -= damage;

    TraceLog(LOG_INFO, "Player took %d damage!", damage);
}

void PlayerDeath(Player* const player)
{
    // play sound
    PlaySound(player->explosion);
    player->deathStartedAt = GetTime();
    player->deathTimer = 0.35f;
}

void DrawPlayer(Player* const player)
{
    Rectangle dest = { player->currPos.x, player->currPos.y, PLAYER_SPRITE_SIDE, PLAYER_SPRITE_SIDE };
    Vector2 origin = { 0, 0 };

    if(player->spawnTimer > 0) 
    {
        DrawSpriteAnimationPro(&player->spawn, dest, origin, 0, SKYBLUE);
    }
    else if(player->deathTimer > 0)
    {
        DrawSpriteAnimationProAtTime(&player->death, player->deathStartedAt, dest, origin, 0, WHITE);
    }
    else
    {
        DrawSpriteAnimationPro(&player->idle, dest, origin, 0, WHITE);
        if (player->drawCollision && !player->invincible)
            DrawRectangleLines(player->collision.x, player->collision.y, player->collisionSide, player->collisionSide, DARKBLUE);
    }

    // Bullet draw
    DrawPooledBullets(&(player->bulletPool));
}