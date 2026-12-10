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

int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    srand(time(NULL));
    const int screenWidth = 800;
    const int screenHeight = 450;

    BulletManager bulletManager;
    InitBulletManager(&bulletManager, 10);
    Player player;
    InitPlayer(&player, 100, (Vector2){screenWidth * 0.5f, screenHeight * 0.5f}, (Vector2){61, 44}, 0.3f);
    AssignTextureCoords(player.entity, (Vector2){6.f, 411.f});

    WorldGenerator worldGen;

    InitWindow(screenWidth, screenHeight, "Window c:");

    InitAtlas("assets/1945_atlas.png");

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    GenerateWorld(&worldGen, 32, 64, 200);

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        SetWindowTitle(TextFormat("Window c: - %d FPS", GetFPS()));
        // Input
        HandlePlayerInput(&player);

        if(player.IsShooting)
        {
            Bullet* b = BulletManagerActivateBullet(&bulletManager);
            if(b != NULL)
            {
                printf("Player shoot!\n");
                PlayerShoot(&player, b);
            }
        }

        // Update
        UpdateWorld(&worldGen);
        UpdatePlayer(&player);
        BulletManagerUpdate(&bulletManager);

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);

            DrawWorld(&worldGen);
            DrawPlayer(&player);
            BulletManagerDraw(&bulletManager);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    DestroyPlayer(&player);
    DestroyBulletManager(&bulletManager);
    DestroyWorldGenerator(&worldGen);
    FreeAtlas();

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}