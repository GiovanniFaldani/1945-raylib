/*******************************************************************************************
*
*   raylib [core] example - basic window
*
*   Example complexity rating: [★☆☆☆] 1/4
*
*   Welcome to raylib!
*
*   To test examples, just press F6 and execute 'raylib_compile_execute' script
*   Note that compiled executable is placed in the same folder as .c file
*
*   To test the examples on Web, press F6 and execute 'raylib_compile_execute_web' script
*   Web version of the program is generated in the same folder as .c file
*
*   You can find all basic examples on C:\raylib\raylib\examples folder or
*   raylib official webpage: www.raylib.com
*
*   Enjoy using raylib. :)
*
*   Example originally created with raylib 1.0, last time updated with raylib 1.0
*
*   Example licensed under an unmodified zlib/libpng license, which is an OSI-certified,
*   BSD-like license that allows static linking with closed source software
*
*   Copyright (c) 2013-2026 Ramon Santamaria (@raysan5)
*
********************************************************************************************/

// Build command: clang -I .\include\ -o .\bin\1945.exe -L .\lib -l raylibdll .\src\main.c

#include "raylib.h"
#include "player.h"
#include "enemy_manager.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

void CheckCollisions(Player* player, EnemyData* enemyData)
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
            }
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

    const char* appDir = GetApplicationDirectory();
    TraceLog(LOG_INFO, "App Directory: %s", appDir);

    ChangeDirectory(appDir);

    Image atlas = LoadImage("./assets/1945_atlas.png");
    if(atlas.data == NULL)
    {
        TraceLog(LOG_ERROR, "Error loading sprite atlas!");
        exit(-1);
    }

    Player player;
    InitPlayer(&player, &atlas, 2, 100.f, 100.f, (Vector2){280.f, 500.f}, 37, true);

    EnemyData enemyData;
    InitEnemyData(&enemyData, &atlas);

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main game loop
    char title[100];
    float time = 0.f;
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        float deltaTime = GetFrameTime();
        int fps = GetFPS();

        sprintf(title, "Delta: %f, FPS: %d", deltaTime, fps);
        SetWindowTitle(title);

        time += deltaTime;

        //----------------------------------------------------------------------------------
        // TODO: Update your variables here
        //----------------------------------------------------------------------------------
        CheckCollisions(&player, &enemyData);
        UpdatePlayer(&player, deltaTime);
        UpdateEnemyData(&enemyData, deltaTime);

        // do collision checks here in a context that is aware of every collision object in the game

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(BLUE);

            // DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);

            // DrawRectangle(200, 200, 150, 100, RED);
            // DrawRectangleLines(200, 350, 150, 100, PINK);
            // DrawRectangleLinesEx((Rectangle){200, 450, 150, 100}, 4, DARKGRAY);

            // DrawTextureEx(atlas, (Vector2){400, 300}, 0.f, 0.5f, WHITE);

            // DrawText();
            // DrawTextEx();

            // GetMousePosition();
            // IsMouseButtonDown();
            // IsKeyDown();

            // Rectangle dest = { 200, 200, 65, 65 };
		    // Vector2 origin = { 0 };
		    // DrawSpriteAnimationPro(&playerIdleAnim, dest, origin, 0, WHITE);

            DrawPlayer(&player);
            DrawEnemyData(&enemyData);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    // Deallocate all objects
    FreeEnemyData(&enemyData);
    FreePlayer(&player);
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}