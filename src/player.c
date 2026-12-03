#include "player.h"
#include <stdlib.h> // TODO use queue for pooling? Or just make fixed size array and delete
#include "raymath.h"

#define PLAYER_SPRITE_SIDE 65
#define BULLET_SPRITE_SIDE // TODO look up on atlas

void InitPlayer(Player* const player, const Image* const atlas, const unsigned int lives,
    const float hSpeed, const float vSpeed, const Vector2 startPos,
    const unsigned int collisionSide, const bool drawCollision)
{
    // Load behavior vars
    player->lives = lives;
    player->hSpeed = hSpeed;
    player->vSpeed = vSpeed;
    player->startPos = startPos;
    player->currPos = startPos;

    player->deathTimer = 0.f;
    player->spawnTimer = 1.f;

    // Make collision box
    player->collisionSide = collisionSide;
    player->collision = (Rectangle) {
        // This is some stupid rounding error thing with floats but floorf makes the collision centered :)
        startPos.x + (0.5f * PLAYER_SPRITE_SIDE) - floorf(0.5f * player->collisionSide), 
        startPos.y + (0.5f * PLAYER_SPRITE_SIDE) - floorf(0.5f * player->collisionSide), 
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

    // TODO init bullet pool
}

void FreePlayer(Player* player)
{
    // TODO Free player bullet pool when implemented

    // Free animation data
    DisposeSpriteAnimation(&player->idle);
    DisposeSpriteAnimation(&player->death);
    DisposeSpriteAnimation(&player->spawn);
}

void HandleInput(Player* const player, const float deltaTime)
{
    if(player->lives <= 0) return; // No more lives, game over
    else if(player->spawnTimer > 0)
    {
        // Move player into screen from startPos and allow no control
        player->currPos.y -= player->vSpeed * deltaTime;
        // decrease timer
        player->spawnTimer -= deltaTime;
    }
    else if(player->deathTimer > 0) // animation duration for 1 full cycle= 7/20 = 0,35s
    {
        // Accept no input and decrease timer
        player->deathTimer -= deltaTime;
        if (player->deathTimer <= 0) // Death animation over, reset position to start and respawn
        {
            player->currPos.x = player->startPos.x;
            player->currPos.y = player->startPos.y;
            player->spawnTimer = 1.f;
        }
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

        // TODO Shooting input handling

    }

    // Update collision position
    player->collision.x = player->currPos.x + (0.5f * PLAYER_SPRITE_SIDE) - floorf(0.5f * player->collisionSide);
    player->collision.y = player->currPos.y + (0.5f * PLAYER_SPRITE_SIDE) - floorf(0.5f * player->collisionSide);
}

void DrawPlayer(Player* const player)
{
    Rectangle dest = { player->currPos.x, player->currPos.y, 65, 65 };
    Vector2 origin = { 0 };

    if(player->spawnTimer > 0) 
    {
        DrawSpriteAnimationPro(&player->spawn, dest, origin, 0, SKYBLUE);
    }
    else if(player->deathTimer > 0)
    {
        DrawSpriteAnimationPro(&player->death, dest, origin, 0, WHITE);
    }
    else
    {
        DrawSpriteAnimationPro(&player->idle, dest, origin, 0, WHITE);
        if (player->drawCollision)
            DrawRectangleLines(player->collision.x, player->collision.y, player->collisionSide, player->collisionSide, DARKBLUE);
    }
}