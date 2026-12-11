// Build command: clang -I .\include\ -o .\bin\1945.exe -L .\lib -l raylibdll .\src\main.c
// Build using CMake:
// cmake -B build
// cmake --build build --config Release

// spawn counts
int flyStraightSpawnCount = 40;
int flyDiagonalRSpawnCount = 20;
int flyDiagonalLSpawnCount = 20;
int bossSpawnCount = 0;

#include "raylib.h"
#include "player.h"
#include "enemy_manager.h"
#include "ui.h"
#include "background.h"
#include "extralife.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int gameOver = 0;

void CheckCollisions(Player* player, EnemyData* enemyData, ExtraLifePool* extraLifePool)
{
    // Check collision between player bullets and enemies
    for(int i = 0; i < player->bulletPool.size; ++i)
    {
        if(!player->bulletPool.bullets[i].active) continue;
        for (int j = 0; j < enemyData->flyStraightEnemies.size; ++j)
        {
            if(!enemyData->flyStraightEnemies.enemies[j].active) continue;
            if(CheckCollisionRecs(player->bulletPool.bullets[i].collision, 
                enemyData->flyStraightEnemies.enemies[j].collision))
            {
                EnemyTakeDamage(&(enemyData->flyStraightEnemies.enemies[j]),
                    player->bulletPool.bullets[i].damage);
                DeactivateBullet(&(player->bulletPool.bullets[i]));
                PlayerScoreUp(player, 20);
                break;
            }
        }

        for (int j = 0; j < enemyData->flyDiagonalREnemies.size; ++j)
        {
            if(!enemyData->flyDiagonalREnemies.enemies[j].active) continue;
            if(CheckCollisionRecs(player->bulletPool.bullets[i].collision, 
                enemyData->flyDiagonalREnemies.enemies[j].collision))
            {
                EnemyTakeDamage(&(enemyData->flyDiagonalREnemies.enemies[j]),
                    player->bulletPool.bullets[i].damage);
                DeactivateBullet(&(player->bulletPool.bullets[i]));
                PlayerScoreUp(player, 20);
                break;
            }
        }

        for (int j = 0; j < enemyData->flyDiagonalLEnemies.size; ++j)
        {
            if(!enemyData->flyDiagonalLEnemies.enemies[j].active) continue;
            if(CheckCollisionRecs(player->bulletPool.bullets[i].collision, 
                enemyData->flyDiagonalLEnemies.enemies[j].collision))
            {
                EnemyTakeDamage(&(enemyData->flyDiagonalLEnemies.enemies[j]),
                    player->bulletPool.bullets[i].damage);
                DeactivateBullet(&(player->bulletPool.bullets[i]));
                PlayerScoreUp(player, 20);
                break;
            }
        }

    }

    // Check collision between player bullets and enemy bullets
    for(int i = 0; i < player->bulletPool.size; ++i)
    {
        if(!player->bulletPool.bullets[i].active) continue;
        for (int j = 0; j < enemyData->bulletPool.size; ++j)
        {
            if(!enemyData->bulletPool.bullets[j].active) continue;
            if(CheckCollisionRecs(player->bulletPool.bullets[i].collision, 
                enemyData->bulletPool.bullets[j].collision))
            {
                DeactivateBullet(&(enemyData->bulletPool.bullets[j]));
                DeactivateBullet(&(player->bulletPool.bullets[i]));
                break;
            }
        }
    }

    // check extra lives collision with player
    for(int i = 0; i < extraLifePool->size; ++i)
    {
        if(!extraLifePool->extraLives[i].active) continue;
        if(CheckCollisionRecs(player->collision, 
                extraLifePool->extraLives[i].collision))
        {
            PlayerExtraLife(player);
            DeactivateExtraLife(&(extraLifePool->extraLives[i]));
            PlayerScoreUp(player, 500);
            break;
        }
    }

    // collisions with player when applicable
    if(player->invincible) return;

    // Check collision between player and enemy bullets
    for(int i = 0; i < enemyData->bulletPool.size; ++i)
    {
        if(!enemyData->bulletPool.bullets[i].active) continue;
        if(CheckCollisionRecs(player->collision, enemyData->bulletPool.bullets[i].collision))
        {
            DeactivateBullet(&(enemyData->bulletPool.bullets[i]));
            PlayerTakeDamage(player, enemyData->bulletPool.bullets[i].damage);
            break;
        }
    }

    // Check collision between player and enemies
    for(int i = 0; i < enemyData->flyStraightEnemies.size; ++i)
    {
        if(!enemyData->flyStraightEnemies.enemies[i].active) continue;
        if(CheckCollisionRecs(player->collision, enemyData->flyStraightEnemies.enemies[i].collision))
        {
            EnemyTakeDamage(&(enemyData->flyStraightEnemies.enemies[i]),
                player->damage);
            PlayerTakeDamage(player, enemyData->flyStraightEnemies.enemies[i].damage);
            break;
        }
    }

    for(int i = 0; i < enemyData->flyDiagonalREnemies.size; ++i)
    {
        if(!enemyData->flyDiagonalREnemies.enemies[i].active) continue;
        if(CheckCollisionRecs(player->collision, enemyData->flyDiagonalREnemies.enemies[i].collision))
        {
            EnemyTakeDamage(&(enemyData->flyDiagonalREnemies.enemies[i]),
                player->damage);
            PlayerTakeDamage(player, enemyData->flyDiagonalREnemies.enemies[i].damage);
            break;
        }
    }

    for(int i = 0; i < enemyData->flyDiagonalLEnemies.size; ++i)
    {
        if(!enemyData->flyDiagonalLEnemies.enemies[i].active) continue;
        if(CheckCollisionRecs(player->collision, enemyData->flyDiagonalLEnemies.enemies[i].collision))
        {
            EnemyTakeDamage(&(enemyData->flyDiagonalLEnemies.enemies[i]),
                player->damage);
            PlayerTakeDamage(player, enemyData->flyDiagonalLEnemies.enemies[i].damage);
            break;
        }
    }

}

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------

    const int screenWidth = 640;
    const int screenHeight = 480;

    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    InitAudioDevice(); 

    const char* appDir = GetApplicationDirectory();
    TraceLog(LOG_INFO, "App Directory: %s", appDir);

    ChangeDirectory(appDir);

    Image atlas = LoadImage("./assets/1945_atlas.png");
    if(atlas.data == NULL)
    {
        TraceLog(LOG_ERROR, "Error loading sprite atlas!");
        exit(-1);
    }

    Music music = LoadMusicStream("assets/audio/background.mp3");
    PlayMusicStream(music);
    SetMasterVolume(.5f);

    Background bg;
    InitBackground(&bg, &atlas, 100, 100);

    Player player;
    InitPlayer(&player, &atlas, 3, 300.f, 300.f, (Vector2){280.f, 400.f}, 37, false);

    EnemyData enemyData;
    InitEnemyData(&enemyData, &atlas);

    UI ui;
    InitUI(&ui, &atlas);

    ExtraLifePool extraLifePool;
    InitExtraLifePool(&extraLifePool, 5, &atlas, 16, false);

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main game loop
    char title[100];
    float time = 0.f;
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        
        UpdateMusicStream(music);

        // Update
        float deltaTime = GetFrameTime();
        int fps = GetFPS();

        sprintf(title, "Delta: %f, FPS: %d", deltaTime, fps);
        SetWindowTitle(title);

        time += deltaTime;

        //----------------------------------------------------------------------------------
        // Update your variables here
        //----------------------------------------------------------------------------------
        // do collision checks here in a context that is aware of every collision object in the game
        if(flyStraightSpawnCount + flyDiagonalRSpawnCount + flyDiagonalLSpawnCount + bossSpawnCount <= 0)
            // trigger game over
            gameOver = 1;

        if(gameOver)
        {
            DeactivateAllEnemies(&enemyData);
        }
        else
        {
            CheckCollisions(&player, &enemyData, &extraLifePool);
            UpdateBackground(&bg, deltaTime);
            UpdatePlayer(&player, deltaTime);
            UpdateEnemyData(&enemyData, &extraLifePool, deltaTime);
            UpdatePooledExtraLives(&extraLifePool, deltaTime);
        }

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(BLUE);
            DrawBackground(&bg);
            DrawPlayer(&player);
            DrawEnemyData(&enemyData);
            DrawPooledExtraLives(&extraLifePool);
            DrawUI(&ui, &player);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    // Deallocate all objects
    FreeBackground(&bg);
    FreePlayer(&player);
    FreeEnemyData(&enemyData);
    FreeUI(&ui);
    FreeExtraLifePool(&extraLifePool);
    UnloadImage(atlas);
    UnloadMusicStream(music);
    CloseAudioDevice();
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}