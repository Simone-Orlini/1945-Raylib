#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "raylib.h"
#include "entity.h"
#include "bullet.h"
#include "player.h"
#include "utilities.h"
#include "bulletManager.h"
#include "worldGenerator.h"
#include "enemyManager.h"

// DEFINES
#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

int main(int argc, char** argv)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    srand(time(NULL));
    const int screenWidth = SCREEN_WIDTH;
    const int screenHeight = SCREEN_HEIGHT;

    InitWindow(screenWidth, screenHeight, "Window c:");
    InitAudioDevice();

    BulletManager playerBulletManager;
    InitBulletManager(&playerBulletManager, 30, (Vector2){0, -1}, 200);
    puts("Initialized bullet manager");
    Player player;
    InitPlayer(&player, 300, (Vector2){screenWidth * 0.5f, screenHeight * 0.8f}, (Vector2){61, 44}, 0.2f);
    puts("Initialized player");
    AssignTextureCoords(&player.Entity, (Vector2){6.f, 411.f});
    
    EnemyManager enemyManager;
    InitEnemyManager(&enemyManager, 20);
    puts("Initialized enemy manager");

    WorldGenerator worldGen;

    InitAtlas("assets/imgs/1945_atlas.png");

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    GenerateWorld(&worldGen, 32, 64, 100);

    puts("Generated world");

    // Audio
    Music soundtrack = LoadMusicStream("assets/audio/background.mp3");
    soundtrack.looping = true;
    SetMusicVolume(soundtrack, 0.2f);
    PlayMusicStream(soundtrack);

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        SetWindowTitle(TextFormat("Window c: - %d FPS", GetFPS()));
        // Input
        HandlePlayerInput(&player);

        if(player.IsShooting)
        {
            Bullet* b = BulletManagerActivateBullet(&playerBulletManager);
            if(b != NULL)
            {
                // printf("Player shoot!\n");
                PlayerShoot(&player, b);
            }
        }

        // Update
        UpdateWorld(&worldGen);
        UpdatePlayer(&player);
        EnemyManagerUpdate(&enemyManager);
        BulletManagerUpdate(&playerBulletManager);
        UpdateMusicStream(soundtrack);

        // Collisions
        EnemyManagerCheckBulletCollisions(&enemyManager, &playerBulletManager.ActiveBullets);
        PlayerCheckBulletCollision(&player, &enemyManager.BulletPool.ActiveBullets);
        PlayerCheckEnemyCollision(&player, &enemyManager.manager.ActiveItems);

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);

            DrawWorld(&worldGen);
            DrawPlayer(&player);
            BulletManagerDraw(&playerBulletManager);
            EnemyManagerDraw(&enemyManager);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    puts("Destroy player");
    DestroyPlayer(&player);
    puts("Destroy bullet manager");
    DestroyBulletManager(&playerBulletManager);
    puts("Destroy world gen");
    DestroyWorldGenerator(&worldGen);
    puts("Destroy atlas");
    FreeAtlas();
    puts("Destroyed enemy manager");
    DestroyEnemyManager(&enemyManager);
    puts("Unloaded soundtrack");
    UnloadMusicStream(soundtrack);
    puts("Closed audio device");
    CloseAudioDevice();

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}